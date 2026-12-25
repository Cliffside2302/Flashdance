#pragma once
#include <vector>

#include <Physics\\Private\\RigidBody.h> //For Object WorldData
//#include <Renderer\\Private\\MeshClass> //For Mesh Data

template <typename Tag>
struct Handle { std::uint32_t index = 0, generation = 0; };

using MeshHandle = Handle<struct MeshTag>;
using RigidBodyHandle = Handle<struct BodyTag>;
using ObjectHandle = Handle<struct ObjectTag>;

// Everything in the viewport and interactable will be a scene object
// Mesh and Rigid Body components are optional (nullptr)
// Not every object will have rigid body but every object needs location data -> maybe solve with inheritance and polymorphism?
// It should not be a deep tree of subclasses.
// The only class that inherits from this is the PlayerController since it holds a camera and extra methods
struct SceneObject
{
	public:
	void Initialize();
	void GetVBufferView();
	void GetIBufferView();

	bool requestDestroy = false;

	private:

	MeshHandle meshComponent = { }; //Handles to vertex and index buffer views residing on the gpu - also the mesh itself
	RigidBodyHandle rigidBodyComponent = { }; //Handled by Physics and holds positional data
	void* vertexBufferViews = nullptr;//Passed to shaders after Buffer Uplaoded to GPU, managed by renderer

};