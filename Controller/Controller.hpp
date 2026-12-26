#if !defined(CONTROLLER_HPP)
#define CONTROLLER_HPP

#include "../Entities/Camera.hpp"
#include "../Entities/Laser.hpp"
#include "../Entities/Frame.hpp"
#include <cstdint>
#include <unordered_map>
#include <functional>
// #include <thread>
#include <queue>
#include <memory>
#include <condition_variable>
#include <vector>

class Controller
{
private:
    const std::chrono::steady_clock::time_point start_time = std::chrono::steady_clock::now();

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

    struct Pending_Operation {
        uint64_t atom_id;
        uint64_t atom_array_id;
        uint64_t required_time;
        Operation operation;
    };

    std::mutex mtx_pending_operations;
    std::condition_variable_any cv_pending_operations;
    std::queue<Pending_Operation> pending_operations;


    std::mutex mtx_free_lasers;
    std::condition_variable_any cv_free_lasers;
    std::queue<Laser_Ref> free_lasers;

    inline static auto capture_shot_cmp = [](const Camera_Entry &x1, const Camera_Entry &x2)
    {
        return x1.timestamp > x2.timestamp;
    };

    std::mutex mtx_capture_shot;
    std::condition_variable_any cv_capture_shot;
    std::priority_queue<Camera_Entry, std::vector<Camera_Entry>, decltype(capture_shot_cmp)> capture_shot;

    Atom_Arrays atomArrays;

    const Cameras cameras;
    const Lasers lasers;

    std::unordered_map<uint64_t, uint64_t> atom_array__camera;

    std::mutex mtx_last_frame;
    std::unordered_map<uint64_t, Frame> last_frames; // key is the camera ID -> its frame

    uint64_t timestamp_now() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start_time).count();
    }

    std::vector<std::jthread> cameras_threads;
    std::vector<std::jthread> laser_threads;

public:
    Controller(Cameras cameras, Atom_Arrays& atomArrays, Lasers &lasers, uint64_t num_lasers);

    void start(size_t num_camera_threads, size_t num_laser_threads);

    void receive_frame(uint64_t timestamp, std::stop_token stop_token);
    bool fire_at_grid(uint64_t timestamp, uint64_t required_time, const uint64_t atom_array_id, uint64_t atom_id, Operation &operation, std::stop_token stop_token);
    void add_latest_frame(uint64_t camera_id, Frame &frame);
    void submit_operation(Pending_Operation pending_operation);

    // bool execute(uint64_t camera)
};

#endif // CONTROLLER_HPP
