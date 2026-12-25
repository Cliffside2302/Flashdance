#pragma once

#include <vector>

template <typename Tag>
struct Handle { std::uint32_t index = 0, generation = 0; };

using MeshHandle = Handle<struct MeshTag>;
using RigidBodyHandle = Handle<struct BodyTag>;
using ObjectHandle = Handle<struct ObjectTag>;
using ResourceHandle = Handle<struct ResourceTag>;