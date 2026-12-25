#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// IDEA: Adds new, own, returns handles to all objects in the scene identified by UIDs.
// CPU Data in manager is kept separate from GPU data (meshes, buffers, etc)
///////////////////////////////////////////////////////////////////////////////////////


#include "SceneObject.h"

//Manages all the object in a scene and owns them
class SceneManager
{
	public:
	void Initialize();
	ObjectHandle CreateObject(); //Creates a new Object and returns its handle
	void EndFrame(); //Destroys all flagged objects and cleans up
	SceneObject* LookupHandle(ObjectHandle handle); //Returns nullptr if the handle is stale
	void DestroyObject(ObjectHandle handle); //Flags an object as to be destroyed in EndFrame()

	private:

	//TODO: These 3 could be make into a template since its very useful in this engine
	std::vector<SceneObject> objectCollection = { }; //Stores the scene objects - index is the same as its handle in slots
	std::vector<ObjectHandle> handles = { }; //Store all handles to the scene Objects
	std::vector<unsigned int> freeSlots; //Stores the free slots of objectCollection and thus slots
};

