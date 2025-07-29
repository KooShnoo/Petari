// hack: sometimes these are inliend, sometimes theya re not.
// a file which requires inlined versions of these functions should #include
// this file. otherwise, they are not inilined and fucntion calls are emitted.

#pragma once
#include "JSystem/JGeometry/TVec.hpp"

inline void TVec3f::zero() { x = y = z = 0; }
// todo lol you do not need this
inline void TVec3f::scale(f32 scalar) { mult(scalar); }
