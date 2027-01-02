#pragma once


///////////////////////////////////////////////////////////////////////////////////////
// IDEA: Adds new, own, returns handles to all objects in the scene identified by UIDs.
// CPU Data in manager is kept separate from GPU data (meshes, buffers, etc)
///////////////////////////////////////////////////////////////////////////////////////

#include <Core\\Public\\HandlePoolTemplate.h>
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
	HandlePool<SceneObject, ObjectHandle> pool = { };
};

