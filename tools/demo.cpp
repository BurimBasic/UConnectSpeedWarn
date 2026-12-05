#include "../src/speedwarn.hpp"
#include "../src/camera_db.hpp"
#include <iostream>
#include <iomanip>
int main(){
    speedwarn::Fix f;f.valid=true;f.headingValid=true;f.lat=55.75;f.lon=37.5;f.heading=0;f.speedKmh=72;
    speedwarn::CameraDb db;
    std::vector<speedwarn::Camera> candidates;
    if(!db.open("build/synthetic.bin")||!db.nearby(f.lat,f.lon,1500,candidates))return 1;
    speedwarn::Engine engine;
    speedwarn::Output o=engine.step(f,0,60,candidates);
    std::cout<<"SIMULATION ONLY | speed "<<o.speedKmh<<" km/h | limit "<<o.limit
             <<" | overspeed "<<(o.speeding?"yes":"no");
    if(o.cameraKnown)std::cout<<" | camera "<<o.cameraId<<" at "<<std::fixed<<std::setprecision(0)<<o.distance<<" m";
    std::cout<<" | sound "<<(o.soundSpeed?"speed":o.soundCamera?"camera":"none")<<"\n";
}
