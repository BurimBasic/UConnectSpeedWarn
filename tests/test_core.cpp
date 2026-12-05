#include "../src/speedwarn.hpp"
#include "../src/camera_db.hpp"
#include <cassert>
#include <iostream>
#include <sstream>
#include <iomanip>
using namespace speedwarn;
static std::string nmea(const std::string& body){
    unsigned char sum=0;for(std::string::size_type i=0;i<body.size();++i)sum^=body[i];
    std::ostringstream s;s<<'$'<<body<<'*'<<std::uppercase<<std::hex<<std::setw(2)<<std::setfill('0')<<static_cast<unsigned>(sum);return s.str();
}
int main(){
    Fix f;
    assert(parseRmc(nmea("GNRMC,123519,A,5545.000,N,03730.000,E,40.0,0.0,051226,,,A"),f));
    assert(f.valid&&f.headingValid&&f.speedKmh>74&&f.speedKmh<75);
    Fix invalid;assert(!parseRmc("$GPRMC,garbage*00",invalid)&&!invalid.valid);
    assert(!parseRmc(nmea("GPRMC,123519,V,5545.000,N,03730.000,E,40.0,0.0,051226,,,A"),invalid));
    assert(!parseRmc(nmea("GPRMC,123519,A,5560.000,N,03730.000,E,40.0,0.0,051226,,,A"),invalid));
    Camera a={1,55.753,37.5,0,60}, opposite={2,55.751,37.5,180,60}, behind={3,55.749,37.5,0,60}, unknown={4,55.751,37.5,-1,60};
    std::vector<Camera> nearby;nearby.push_back(a);nearby.push_back(opposite);nearby.push_back(behind);nearby.push_back(unknown);
    Engine e;Output o=e.step(f,0,60,nearby);
    assert(o.gpsValid&&o.limitKnown&&o.speeding&&o.soundSpeed&&o.cameraId==1&&o.distance>300&&o.distance<350);
    assert(!e.step(f,0,60,nearby).soundSpeed&&!e.step(f,0,60,nearby).soundCamera);
    o=e.step(f,4,60,nearby);assert(!o.gpsValid&&!o.limitKnown&&!o.cameraKnown&&!o.soundCamera);
    e.reset();f.speedKmh=55;o=e.step(f,0,60,nearby);assert(o.cameraKnown&&!o.soundCamera&&!o.speeding);
    f.speedKmh=65;o=e.step(f,0,0,nearby);assert(!o.limitKnown&&o.soundCamera);assert(!e.step(f,0,0,nearby).soundCamera);
    f.headingValid=false;assert(!e.step(f,0,60,nearby).cameraKnown);
    f.headingValid=true;f.speedKmh=0;assert(!e.step(f,0,60,nearby).cameraKnown);
    Settings s;s.speedSoundOver=20;Engine custom(s);f.speedKmh=79;
    o=custom.step(f,0,60,nearby);assert(o.speeding&&!o.soundSpeed);
    f.speedKmh=81;assert(custom.step(f,0,60,nearby).soundSpeed);
    f.speedKmh=78;assert(!custom.step(f,0,60,nearby).soundSpeed);
    f.speedKmh=76;custom.step(f,0,60,nearby);f.speedKmh=81;assert(custom.step(f,0,60,nearby).soundSpeed);
    s.cameraSound=false;Engine quiet(s);assert(!quiet.step(f,0,0,nearby).soundCamera);
    assert(distanceMeters(0,179.999,0,-179.999)<225);
    CameraDb db;
    std::vector<Camera> loaded;
    assert(!db.nearby(55.75,37.5,1200,loaded));
    assert(db.open("build/synthetic.bin"));
    assert(db.nearby(55.75,37.5,1200,loaded)&&loaded.size()==4);
    assert(db.nearby(0,0,1200,loaded)&&loaded.empty());
    assert(!db.open("data/synthetic.csv"));
    assert(!db.nearby(0,0,1200,loaded));
    std::cout<<"core tests passed\n";
}
