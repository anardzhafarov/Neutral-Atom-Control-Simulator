#if !defined(CAMERA_HPP)
#define CAMERA_HPP

#include <cstdint>
#include "AtomArray.hpp"
#include "Frame.hpp"

class Camera
{
private:
    const AtomArray &atomArray;
    uint64_t next_frame_id = 0;
    uint64_t camera_id;

public:
    Camera(uint64_t camera_id, AtomArray &atomArray);

    Frame shoot(uint64_t timestamp);
    uint64_t get_camera_id() const;

    const AtomArray &get_atomArray() const;
};

#endif // CAMERA_HPP
