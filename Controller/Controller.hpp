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
    using Laser_Ref = std::reference_wrapper<Laser>;
    using Cameras = std::unordered_map<uint64_t, Cam_Ref> &;
    using Lasers = std::unique_ptr<Laser_Ref[]> &;
    using Atom_Arrays = std::unordered_map<uint64_t, AtomArray&>;
    using Operation = std::function<bool(AtomArray &, uint64_t, int, int)>;

    uint64_t num_lasers;
    uint64_t next_laser = 0;

    struct Camera_Entry
    {
        Cam_Ref camera;
        uint64_t last_used;
        uint64_t timestamp;
    };

    struct Busy_Laser {
        Laser_Ref laser;
        uint64_t sree_timestamp;
    };

    struct Pending_Operation {
        uint64_t atom_id;
        uint64_t atom_array_id;
        uint64_t required_time;
        Operation& operation;
    };

    std::queue<Pending_Operation> pending_commands;

    std::queue<Laser_Ref> free_lasers;
    std::queue<Busy_Laser> busy_lasers;

    inline static auto capture_shot_cmp = [](const Camera_Entry &x1, const Camera_Entry &x2)
    {
        return x1.timestamp > x2.timestamp;
    };

    std::priority_queue<Camera_Entry, std::vector<Camera_Entry>, decltype(capture_shot_cmp)> capture_shot;

    Atom_Arrays atomArrays;

    const Cameras cameras;
    const Lasers lasers;

    std::unordered_map<uint64_t, uint64_t> atom_array__camera;
    std::unordered_map<uint64_t, Frame> last_frames; // key is the camera ID -> its frame
    std::optional<uint64_t> freshest_frame;

public:
    Controller(Cameras cameras, Atom_Arrays& atomArrays, Lasers &lasers, uint64_t num_lasers);
    void receive_frame(uint64_t timestamp);
    void fire_at_grid(uint64_t timestamp, uint64_t required_time, const uint64_t atom_array_id, uint64_t atom_id, Operation &operation);
    void add_latest_frame(uint64_t camera_id, Frame &frame);

    // bool execute(uint64_t camera)
};

#endif // CONTROLLER_HPP
