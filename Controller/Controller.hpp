#if !defined(CONTROLLER_HPP)
#define CONTROLLER_HPP

#include "../Entities/Camera.hpp"
#include "../Entities/Laser.hpp"
#include "../Entities/Frame.hpp"
#include <cstdint>
#include <unordered_map>
#include <functional>
#include <optional>
#include <queue>
#include <memory>
#include <queue>
#include <utility>

class Controller
{
private:
    using Cam_Ref = std::reference_wrapper<Camera>;
    // using Cameras = std::unordered_map<uint64_t, Cam_Ref> &;
    using Cameras = std::queue<Cam_Ref> &;
    using Lasers = std::unique_ptr<std::reference_wrapper<Laser>[]> &;
    using Operation = std::function<bool(AtomArray &, uint64_t, int, int)>;

    uint64_t num_lasers;
    uint64_t next_laser = 1;

    struct Camera_Entry
    {
        Cam_Ref camera;
        uint64_t last_used;
        uint64_t timestamp;
    };

    inline static auto capture_shot_cmp = [](const Camera_Entry &x1, const Camera_Entry &x2)
    {
        return x1.timestamp > x2.timestamp;
    };

    // inline static auto laser_fire_cmp = [](const Camera_Entry &x1, const Camera_Entry &x2)
    // {
    //     return x1.timestamp < x2.timestamp;
    // };

    std::priority_queue<Camera_Entry, std::vector<Camera_Entry>, decltype(capture_shot_cmp)> capture_shot;
    // std::priority_queue<Camera_Entry, std::vector<Camera_Entry>, decltype(laser_fire_cmp)> laser_fire;
    const Cameras cameras;
    const Lasers lasers;
    std::unordered_map<uint64_t, Frame> last_frames; // key is the camera ID
    std::optional<uint64_t> freshest_frame;

public:
    Controller(Cameras cameras, Lasers &lasers, uint64_t num_lasers);
    void receive_frame(uint64_t timestamp);
    void make_a_shot(uint64_t timestamp, Operation &operation);
    void add_latest_frame(uint64_t camera_id, Frame &frame);

    // bool execute(uint64_t camera)
};

#endif // CONTROLLER_HPP
