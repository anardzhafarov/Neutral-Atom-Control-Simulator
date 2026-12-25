#include "Camera.hpp"

Camera::Camera(uint64_t camera_id, AtomArray &atomArray)
    : atomArray(atomArray), camera_id(camera_id) {}

Frame Camera::shoot(uint64_t timestamp)
{
    return Frame(++next_frame_id, camera_id, timestamp, atomArray.get_positions());
}

uint64_t Camera::get_camera_id() const
{
    return camera_id;
}

const AtomArray &Camera::get_atomArray() const {
    return atomArray;
}