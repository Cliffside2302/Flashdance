#pragma once
#include <vector>

#include <Core\\Public\\EngineHandles.h>

template <typename T, typename HandleT>
class HandlePool
{
	//Callable by Engine
	public:
	HandleT Add(); //Creates a new Slot in pool
	HandleT Add(T&& existing); //Moves finished object inside pool
    T* LookupHandle(HandleT handle); //Returns pointer to Object of Handle
	void DestroyHandle(HandleT handle); //Only Flags
	void EndFrame(); //Cleans up and releases flagged resources

	private:
    struct Slot
    {
        T object = { };
        std::uint32_t generation = 0;
        bool flaggedDestroy = false;
    };

	std::vector<std::uint32_t> freeSlots = { };
    std::vector<Slot> slots = { };
};

template<typename T, typename HandleT>
inline HandleT HandlePool<T, HandleT>::Add()
{
    std::uint32_t gen = 0;
    std::uint32_t ind = 0;

    if ( freeSlots.empty() )
    {
        slots.push_back(Slot()); //Add new
        ind = slots.size() - 1; //Index for it
        gen = 1; //Brand new slot, so gen = 1
    }
    else
    {
        ind = freeSlots.back(); //keeps number of freed up slots in vector of SceneObjects
        freeSlots.pop_back(); //take free slot out
        slots.at(ind).object = T(); //Create new object in free Slot
        gen = slots.at(ind).generation; // keep generation of handle of free slot, since it was increased by cleanup
    }

    return HandleT(ind, gen);
}

template<typename T, typename HandleT>
inline HandleT HandlePool<T, HandleT>::Add(T&& existing)
{
    std::uint32_t gen = 0;
    std::uint32_t ind = 0;

    if ( freeSlots.empty() )
    {
        slots.push_back(Slot());
        ind = slots.size() - 1; //Index for it
        slots.at(ind).object = existing;
        slots.at(ind).generation = 1;
        gen = 1; //Brand new slot, so gen = 1
    }
    else
    {
        ind = freeSlots.back(); //keeps number of freed up slots in vector of SceneObjects
        freeSlots.pop_back(); //take free slot out
        slots.at(ind).object = existing; //Create new object in free Slot
        gen = slots.at(ind).generation; // keep generation of handle of free slot, since it was increased by cleanup
    }

    return HandleT(ind, gen);
}

template<typename T, typename HandleT>
inline T* HandlePool<T, HandleT>::LookupHandle(HandleT handle)
{
    if ( handle.index >= slots.size() ) return nullptr; //Out of bounds vector
    if ( slots.at(handle.index).generation != handle.generation ) return nullptr; //Handle is stale

    T* ptr = &slots.at(handle.index).object;
    return ptr;
}

template<typename T, typename HandleT>
inline void HandlePool<T, HandleT>::DestroyHandle(HandleT handle)
{
    Slot& s = slots.at(handle.index);
    s.flaggedDestroy = true; //Flag for destroy AFTER work is done
}

template<typename T, typename HandleT>
inline void HandlePool<T, HandleT>::EndFrame()
{
    for ( unsigned int i = 0 ; i < slots.size() ; ++i)
    {
        Slot& s = slots.at(i);

        if ( s.flaggedDestroy )
        {
            s.object = { };
            s.generation++; //Destroy object and increase generation by one so old handles become
            this->freeSlots.push_back(i);
        }
    }
}
