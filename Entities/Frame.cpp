#include "Frame.hpp"

Frame::Frame(uint64_t frame_id, uint64_t camera_id, uint64_t timestamp, const std::unordered_map<uint64_t, std::pair<int, int>> &positions)
    : camera_id(camera_id), frame_id(frame_id), timestamp(timestamp), positions(positions) {}

uint64_t Frame::get_frame_id() const
{
    return frame_id;
}

uint64_t Frame::get_camera_id() const
{
    return camera_id;
}

uint64_t Frame::get_timestamp() const
{
    return timestamp;
}

bool Frame::contains(uint64_t atom_id) const
{
    return positions.contains(atom_id);
}

std::pair<int, int> Frame::get_coordinates(uint64_t atom_id) const
{
    return positions.at(atom_id);
}

std::unordered_map<uint64_t, std::pair<int, int>> Frame::get_positions() const
{
    return positions;
}

uint64_t Frame::size() const
{
    return positions.size();
}