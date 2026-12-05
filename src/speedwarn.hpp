#ifndef SPEEDWARN_HPP
#define SPEEDWARN_HPP
#include <vector>
#include <string>

namespace speedwarn {
struct Fix {
    double lat, lon, speedKmh, heading;
    bool valid, headingValid;
    Fix():lat(0),lon(0),speedKmh(0),heading(0),valid(false),headingValid(false){}
};
struct Camera {
    unsigned long id;
    double lat, lon, heading; // direction of travel, not camera lens; -1 = unknown
    unsigned limit;
};
struct Settings {
    double lookaheadSeconds, minDistance, maxDistance, speedSoundOver, hysteresis, maxFixAge;
    bool cameraSound, soundOnlyOverspeed;
    Settings();
};
struct Output {
    bool gpsValid, limitKnown, speeding, soundSpeed, cameraKnown, soundCamera;
    unsigned limit;
    unsigned long cameraId;
    double speedKmh, distance;
    Output();
};
double distanceMeters(double lat1,double lon1,double lat2,double lon2);
double bearingDegrees(double lat1,double lon1,double lat2,double lon2);
bool parseRmc(const std::string& line, Fix& fix);
class Engine {
    Settings settings_;
    bool speedAlarm_;
    unsigned lastLimit_;
    std::vector<unsigned long> announced_;
public:
    explicit Engine(const Settings& settings = Settings());
    Output step(const Fix& fix, double ageSeconds, unsigned roadLimit,
                const std::vector<Camera>& nearby);
    void reset();
};
}
#endif
