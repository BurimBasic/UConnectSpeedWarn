#include "speedwarn.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <sstream>
#include <limits>
namespace speedwarn {
static const double PI=3.14159265358979323846;
static bool finiteNumber(double x){return x==x && std::fabs(x)<=std::numeric_limits<double>::max();}
static bool coords(double lat,double lon){return finiteNumber(lat)&&finiteNumber(lon)&&std::fabs(lat)<=90&&std::fabs(lon)<=180;}
static double rad(double x){return x*PI/180;}
static double angle(double a,double b){double d=std::fabs(a-b);return d>180?360-d:d;}
double distanceMeters(double a,double b,double c,double d){
    double x=std::sin(rad(c-a)/2),y=std::sin(rad(d-b)/2);
    double h=x*x+std::cos(rad(a))*std::cos(rad(c))*y*y;
    h=std::max(0.0,std::min(1.0,h));
    return 12742000*std::asin(std::sqrt(h));
}
double bearingDegrees(double a,double b,double c,double d){
    double dl=rad(d-b);
    double y=std::sin(dl)*std::cos(rad(c));
    double x=std::cos(rad(a))*std::sin(rad(c))-std::sin(rad(a))*std::cos(rad(c))*std::cos(dl);
    return std::fmod(std::atan2(y,x)*180/PI+360,360);
}
static bool number(const std::string& s,double& out){
    if(s.empty())return false;
    char* end=0;out=std::strtod(s.c_str(),&end);
    return end==s.c_str()+s.size()&&finiteNumber(out);
}
static bool position(const std::string& s,const std::string& hemi,bool lat,double& out){
    double v;if(!number(s,v)||v<0)return false;
    double deg=std::floor(v/100),mins=v-deg*100;
    if(mins>=60)return false;
    if(hemi!=(lat?"N":"E")&&hemi!=(lat?"S":"W"))return false;
    out=deg+mins/60;if(hemi=="S"||hemi=="W")out=-out;
    return std::fabs(out)<=(lat?90:180);
}
static int hex(char c){if(c>='0'&&c<='9')return c-'0';if(c>='A'&&c<='F')return c-'A'+10;if(c>='a'&&c<='f')return c-'a'+10;return -1;}
bool parseRmc(const std::string& line,Fix& fix){
    fix=Fix();
    if(line.size()>128||line.empty()||line[0]!='$')return false;
    std::string::size_type star=line.find('*');
    if(star==std::string::npos||star+2>=line.size())return false;
    for(std::string::size_type i=star+3;i<line.size();++i)if(line[i]!='\r'&&line[i]!='\n')return false;
    int hi=hex(line[star+1]),lo=hex(line[star+2]);if(hi<0||lo<0)return false;
    unsigned char check=0;for(std::string::size_type i=1;i<star;++i)check^=static_cast<unsigned char>(line[i]);
    if(check!=hi*16+lo)return false;
    std::vector<std::string> f;std::istringstream stream(line.substr(1,star-1));std::string field;
    while(std::getline(stream,field,','))f.push_back(field);
    if(f.size()<10||f[0].size()!=5||f[0].substr(2)!="RMC"||f[2]!="A")return false;
    double knots;
    if(!position(f[3],f[4],true,fix.lat)||!position(f[5],f[6],false,fix.lon)||!number(f[7],knots)||knots<0||knots>200)return false;
    fix.speedKmh=knots*1.852;
    fix.headingValid=number(f[8],fix.heading)&&fix.heading>=0&&fix.heading<360;
    fix.valid=true;return true;
}
Settings::Settings():lookaheadSeconds(25),minDistance(200),maxDistance(1000),speedSoundOver(0),hysteresis(3),maxFixAge(3),cameraSound(true),soundOnlyOverspeed(true){}
Output::Output():gpsValid(false),limitKnown(false),speeding(false),soundSpeed(false),cameraKnown(false),soundCamera(false),limit(0),cameraId(0),speedKmh(0),distance(0){}
Engine::Engine(const Settings& s):settings_(s),speedAlarm_(false),lastLimit_(0){}
void Engine::reset(){speedAlarm_=false;lastLimit_=0;announced_.clear();}
Output Engine::step(const Fix& f,double age,unsigned roadLimit,const std::vector<Camera>& nearby){
    Output o;
    if(!f.valid||!coords(f.lat,f.lon)||!finiteNumber(age)||age<0||age>settings_.maxFixAge||!finiteNumber(f.speedKmh)||f.speedKmh<0||f.speedKmh>370){speedAlarm_=false;lastLimit_=0;return o;}
    o.gpsValid=true;o.speedKmh=f.speedKmh;
    if(roadLimit>0&&roadLimit<=200){
        o.limitKnown=true;o.limit=roadLimit;o.speeding=f.speedKmh>roadLimit;
        if(lastLimit_!=roadLimit)speedAlarm_=false;
        double trigger=roadLimit+std::max(0.0,settings_.speedSoundOver);
        if(!speedAlarm_&&f.speedKmh>trigger){o.soundSpeed=true;speedAlarm_=true;}
        else if(f.speedKmh<=std::max(0.0,trigger-settings_.hysteresis))speedAlarm_=false;
    }else speedAlarm_=false;
    lastLimit_=o.limit;
    if(!f.headingValid||!finiteNumber(f.heading)||f.heading<0||f.heading>=360||f.speedKmh<5)return o;
    double range=std::max(settings_.minDistance,std::min(settings_.maxDistance,f.speedKmh/3.6*settings_.lookaheadSeconds));
    const Camera* best=0;
    for(std::vector<Camera>::const_iterator i=nearby.begin();i!=nearby.end();++i){
        if(!coords(i->lat,i->lon)||i->id==0||!finiteNumber(i->heading)||i->heading<0||i->heading>=360)continue;
        double d=distanceMeters(f.lat,f.lon,i->lat,i->lon);
        if(d<10||d>range||angle(f.heading,i->heading)>35||angle(f.heading,bearingDegrees(f.lat,f.lon,i->lat,i->lon))>25)continue;
        if(!best||d<o.distance||(d==o.distance&&i->id<best->id)){best=&*i;o.distance=d;}
    }
    // Forget a camera only after it leaves the caller's nearby search window.
    for(std::vector<unsigned long>::iterator i=announced_.begin();i!=announced_.end();){
        bool present=false;
        for(std::vector<Camera>::const_iterator c=nearby.begin();c!=nearby.end();++c)if(c->id==*i){present=true;break;}
        if(!present)i=announced_.erase(i);else ++i;
    }
    if(best){
        o.cameraKnown=true;o.cameraId=best->id;
        bool over=best->limit>0&&best->limit<=200&&f.speedKmh>best->limit;
        if(settings_.cameraSound&&(!settings_.soundOnlyOverspeed||over)&&std::find(announced_.begin(),announced_.end(),best->id)==announced_.end()){
            if(announced_.size()<128){announced_.push_back(best->id);o.soundCamera=!o.soundSpeed;}
        }
    }
    return o;
}
}
