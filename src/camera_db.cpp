#include "camera_db.hpp"
#include <cmath>
#include <cstring>
namespace speedwarn {
static unsigned long u32(const unsigned char* b){
    return (unsigned long)b[0]|((unsigned long)b[1]<<8)|((unsigned long)b[2]<<16)|((unsigned long)b[3]<<24);
}
static double i32(const unsigned char* b){
    unsigned long v=u32(b);
    return v>=2147483648UL?double(v)-4294967296.0:double(v);
}
bool CameraDb::open(const char* path){
    file_.close();file_.clear();count_=0;ready_=false;file_.open(path,std::ios::binary);
    unsigned char b[8];
    if(!file_.read(reinterpret_cast<char*>(b),8)||std::memcmp(b,"USW1",4)!=0)return false;
    unsigned long n=u32(b+4);if(n>10000000UL)return false;
    file_.seekg(0,std::ios::end);
    if(file_.tellg()!=std::streamoff(8+16*n))return false;
    count_=n;ready_=true;return true;
}
bool CameraDb::read(unsigned long index,Camera& o){
    if(index>=count_)return false;
    unsigned char b[16];file_.clear();file_.seekg(std::streamoff(8+16*index),std::ios::beg);
    if(!file_.read(reinterpret_cast<char*>(b),16))return false;
    o.id=u32(b);o.lat=i32(b+4)/1000000;o.lon=i32(b+8)/1000000;
    unsigned h=b[12]+256*b[13];o.heading=h==65535?-1:double(h);o.limit=b[14];
    return o.id!=0&&std::fabs(o.lat)<=90&&std::fabs(o.lon)<=180&&(h<360||h==65535)&&o.limit<=200&&b[15]==0;
}
bool CameraDb::nearby(double lat,double lon,double radius,std::vector<Camera>& out){
    out.clear();
    if(!ready_||!file_.is_open()||!(std::fabs(lat)<=90)||!(std::fabs(lon)<=180)||!(radius>0&&radius<=10000))return false;
    double delta=radius/110000.0;unsigned long lo=0,hi=count_;Camera c;
    while(lo<hi){
        unsigned long mid=lo+(hi-lo)/2;if(!read(mid,c))return false;
        if(c.lat<lat-delta)lo=mid+1;else hi=mid;
    }
    std::vector<Camera> found;
    for(unsigned long i=lo;i<count_;++i){
        if(i-lo>=50000)return false;
        if(!read(i,c))return false;
        if(c.lat>lat+delta)break;
        if(distanceMeters(lat,lon,c.lat,c.lon)<=radius){
            if(found.size()>=2048)return false;
            found.push_back(c);
        }
    }
    out.swap(found);return true;
}
}
