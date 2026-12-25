#include "Controller.hpp"

Controller::Controller(Cameras &cameras, std::unordered_map<uint64_t, AtomArray&> atomArrays, Lasers lasers, uint64_t num_lasers)
    : num_lasers(num_lasers), atomArrays(atomArrays), cameras(cameras), lasers(lasers)
{
    for (auto& [camera_id, camera_entity] : cameras)
    {
        capture_shot.push(Camera_Entry{camera_entity, 0, 0});
    }
}

void Controller::receive_frame(uint64_t timestamp)
{
    if (capture_shot.empty() && cameras.empty())
    {
        return;
    }

    Camera_Entry camera_entity = capture_shot.top();
    capture_shot.pop();

    Camera &toMake = camera_entity.camera.get();
    Frame newFrame = toMake.shoot(timestamp);

    add_latest_frame(toMake.get_camera_id(), newFrame);

    capture_shot.push(Camera_Entry{std::ref(toMake), camera_entity.last_used, timestamp});
}

void Controller::add_latest_frame(uint64_t camera_id, Frame &frame)
{
    if (!last_frames.contains(camera_id))
    {
        last_frames.insert({camera_id, std::move(frame)});
    }
    else if (last_frames.at(camera_id).get_timestamp() < frame.get_timestamp())
    {
        last_frames.at(camera_id) = std::move(frame);
    }

    if (freshest_frame)
    {
        if (last_frames.at(freshest_frame.value()).get_timestamp() < frame.get_timestamp())
        {
            freshest_frame = frame.get_camera_id();
        }
    }
    else
    {
        freshest_frame = frame.get_camera_id();
    }
}

void Controller::fire_at_grid(uint64_t timestamp, Cam_Ref camera, Operation &operation)
{
    if (!freshest_frame)
    {
        return;
    }

    Laser curr_laser = lasers[next_laser++ % num_lasers];
    Frame &curr_frame = last_frames.at(*freshest_frame);
    std::unordered_map<uint64_t, std::pair<int, int>> positions = curr_frame.get_positions();
    for (auto &[atom_id, coordinates] : positions)
    {
        curr_laser.fire(atom_id, atomArrays.at(cameras.at(curr_frame.get_camera_id()).get().get_atomArray().get_atomArray_id()), coordinates.first, coordinates.second, operation);
    }

}