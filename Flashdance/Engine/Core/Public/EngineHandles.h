#pragma once

#include <cstdint>

template <typename Object>
struct Handle { std::uint32_t index = 0, generation = 0; };

using MeshHandle = Handle<struct MeshTag>;
using RigidBodyHandle = Handle<struct RigidBodyTag>;
using ObjectHandle = Handle<struct SceneObjectTag>;
using ResourceHandle = Handle<struct ResourceTag>;