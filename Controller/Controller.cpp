#include "Controller.hpp"

Controller::Controller(Cameras &cameras, Atom_Arrays& atomArrays, Lasers lasers, uint64_t num_lasers)
    : num_lasers(num_lasers), free_lasers(std::deque<Laser_Ref>(lasers.get(), lasers.get() + num_lasers)), atomArrays(atomArrays), cameras(cameras), lasers(lasers)
{
    for (auto& [camera_id, camera_entity] : cameras)
    {
        capture_shot.push(Camera_Entry{camera_entity, 0, 0});
    }

    for (auto& [camera_id, camera_entity] : cameras) {
        atom_array__camera.insert({camera_entity.get().get_atomArray().get_atomArray_id(), camera_id});
    }
}

void Controller::receive_frame(uint64_t timestamp, std::stop_token stop_token)
{
    if (cameras.empty())
        return;

    std::unique_lock lock_capture_shot(mtx_capture_shot);
    cv_capture_shot.wait(lock_capture_shot, stop_token, [this] {
        return !capture_shot.empty();
    });

    if (stop_token.stop_requested())
        return;

    Camera_Entry camera_entity = capture_shot.top();
    capture_shot.pop();
    lock_capture_shot.unlock();

    Camera &toMake = camera_entity.camera.get();
    Frame newFrame = toMake.shoot(timestamp);


    add_latest_frame(toMake.get_camera_id(), newFrame);

    lock_capture_shot.lock();
    capture_shot.push(Camera_Entry{std::ref(toMake), camera_entity.last_used, timestamp});
    cv_capture_shot.notify_one();
    lock_capture_shot.unlock();
}

void Controller::add_latest_frame(uint64_t camera_id, Frame &frame)
{
    std::unique_lock lock_last_frame(mtx_last_frame);
    if (!last_frames.contains(camera_id))
    {
        last_frames.insert({camera_id, std::move(frame)});
    }
    else if (last_frames.at(camera_id).get_timestamp() < frame.get_timestamp())
    {
        last_frames.at(camera_id) = std::move(frame);
    }
}

void Controller::submit_operation(Pending_Operation pending_operation) {
    std::unique_lock lock_pending_operations(mtx_pending_operations);
    pending_operations.push(pending_operation);
    lock_pending_operations.unlock();
    cv_pending_operations.notify_one();
}

bool Controller::fire_at_grid(uint64_t timestamp, uint64_t required_time,
                              const uint64_t atom_array_id, const uint64_t atom_id, Operation &operation, std::stop_token stop_token)
{
    std::unique_lock lock_free_lasers(mtx_free_lasers);
    cv_free_lasers.wait(lock_free_lasers, stop_token, [this, stop_token] {
        return !free_lasers.empty();
    });

    if (stop_token.stop_requested())
        return false;

    Laser& curr_laser = free_lasers.front();
    free_lasers.pop();
    lock_free_lasers.unlock();

    std::unique_lock lock_last_frames(mtx_last_frame);
    Frame& curr_frame = last_frames.at(atom_array__camera.at(atom_array_id));
    std::unordered_map<uint64_t, std::pair<int, int>> positions = curr_frame.get_positions();
    lock_last_frames.unlock();

    std::pair<int, int> atom_x_y = positions.at(atom_id);
    bool res = curr_laser.fire(
    atom_id, std::chrono::milliseconds(required_time),
    atomArrays.at(atom_array_id),
    atom_x_y.first, atom_x_y.second, operation);

    lock_free_lasers.lock();
    free_lasers.push(std::ref(curr_laser));
    cv_free_lasers.notify_one();
    lock_free_lasers.unlock();
    return res;
}

void Controller::start(size_t num_camera_threads, size_t num_laser_threads) {
    for (size_t i = 0; i < num_camera_threads; i++) {
        cameras_threads.emplace_back([this](std::stop_token stop_token) {
            while (!stop_token.stop_requested()) {
                receive_frame(timestamp_now(), stop_token);
            }
        });
    }
    for (size_t i = 0; i < num_laser_threads; i++) {
        laser_threads.emplace_back([this](std::stop_token stop_token) {
            while (!stop_token.stop_requested()) {
                std::unique_lock lock_pending_operations(mtx_pending_operations);
                cv_pending_operations.wait(lock_pending_operations, stop_token,[this] {
                    return !pending_operations.empty();
                });

                if (stop_token.stop_requested())
                    return;

                Pending_Operation pending_operation = pending_operations.front();
                pending_operations.pop();
                lock_pending_operations.unlock();
                fire_at_grid(timestamp_now(), pending_operation.required_time, pending_operation.atom_array_id, pending_operation.atom_id, pending_operation.operation, stop_token);
            }
        });
    }
}