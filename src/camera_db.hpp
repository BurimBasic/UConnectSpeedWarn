#ifndef CAMERA_DB_HPP
#define CAMERA_DB_HPP
#include "speedwarn.hpp"
#include <fstream>
namespace speedwarn {
// Read-only sorted latitude index; no whole-database allocation.
class CameraDb {
    std::ifstream file_;
    unsigned long count_;
    bool ready_;
    CameraDb(const CameraDb&);
    CameraDb& operator=(const CameraDb&);
    bool read(unsigned long index, Camera& out);
public:
    CameraDb():count_(0),ready_(false){}
    bool open(const char* path);
    // False means unavailable/corrupt/too dense. Output is cleared on failure.
    bool nearby(double lat,double lon,double radius,std::vector<Camera>& out);
};
}
#endif
