#include "Controller.hpp"

Controller::Controller(Cameras &cameras, Lasers lasers, uint64_t num_lasers)
    : num_lasers(num_lasers), cameras(cameras), lasers(lasers)
{
    int init_size = cameras.size();
    for (int i = 0; i < init_size; i++)
    {
        capture_shot.push(Camera_Entry{cameras.front(), 0, 0});
        // laser_fire.push(Camera_Entry{cameras.front(), 0, 0});
        cameras.pop();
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
        if (freshest_frame.value() < frame.get_timestamp())
        {
            freshest_frame = frame.get_camera_id();
        }
    }
    else
    {
        freshest_frame = frame.get_camera_id();
    }
}

// void Controller::make_a_shot(uint64_t timestamp, std::funct<void(Atom)>)
// {
//     if (!freshest_frame)
//     {
//         return;
//     }

//     Laser curr_laser = lasers[next_laser++ % num_lasers];
//     Frame &curr_frame = last_frames.at(*freshest_frame);
//     std::unordered_map<uint64_t, std::pair<int, int>> positions = curr_frame.get_positions();
//     for (auto &[atom_id, coordinates] : positions)
//     {
//         curr_laser.fire()
//     }

//     curr_laser.fire()
// }