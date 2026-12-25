#pragma once
#include <vector>


#include <Physics\\Private\\RigidBody.h> //For Object WorldData
//#include <Renderer\\Private\\MeshClass> //For Mesh Data

#include <Core\\Private\\EngineHandles.h>

// Everything in the viewport and interactable will be a scene object
// Mesh and Rigid Body components are optional (nullptr)
// Not every object will have rigid body but every object needs location data (e.g. modelmatrix)
// It should not be a deep tree of subclasses.
// The only class that inherits from this is the PlayerController since it holds a camera and extra methods

//Holds only transforms and Handles to components
struct SceneObject
{
	public:
	void Initialize();
	void Destroy(); //Call components destroy methods

	bool requestDestroy = false;

	private:

	MeshHandle meshComponent = { }; //Handles to vertex and index buffer views residing on the gpu - also the mesh itself
	RigidBodyHandle rigidBodyComponent = { }; //Handled by Physics and holds positional data
	void* vertexBufferViews = nullptr;//Passed to shaders after Buffer Uplaoded to GPU, managed by renderer

};