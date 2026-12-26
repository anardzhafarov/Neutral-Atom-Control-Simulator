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

void Controller::fire_at_grid(uint64_t timestamp, uint64_t required_time,
    const uint64_t atom_array_id, const uint64_t atom_id, Operation &operation)
{
    // if (!freshest_frame) {
    //     return;
    // }

    // Laser curr_laser = lasers[next_laser++ % num_lasers];

    if (free_lasers.empty()) {
        pending_commands.push(Pending_Operation{atom_id, atom_array_id, required_time, operation});
        return;
    }

    Laser& curr_laser = free_lasers.front();
    free_lasers.pop();
    busy_lasers.push(Busy_Laser{curr_laser, required_time + timestamp});


    Frame &curr_frame = last_frames.at(cameras.at(atom_array__camera.at(atom_array_id)).get().get_camera_id());
    std::unordered_map<uint64_t, std::pair<int, int>> positions = curr_frame.get_positions();
    std::pair<int, int> atom_x_y = positions.at(atom_id);
    curr_laser.fire(
        atom_id, atomArrays.at(cameras.at(curr_frame.get_camera_id()).get().get_atomArray().get_atomArray_id()),
        atom_x_y.first, atom_x_y.second, operation);

}