#ifndef _AliceMemoryManagementH_
#define _AliceMemoryManagementH_

#include "Headers/AliceDevelopmentTypes.h"
#include "Headers/ForwardInclude.h"
#include "External/Libraries.h"

typedef struct Struct__AliceAllocationChunk AliceAllocationChunk;
typedef struct Struct__AliceAllocationArena AliceAllocationArena;
typedef struct Struct__AliceAllocationArenaMark AliceAllocationArenaMark;

#define ALICE_MAIN_MARK_STACK_SIZE 128
#define ALICE_ARENA_ALIGNMENT (8)

extern AliceAllocationArena* MainArena;

static Usize ArenaAlignment(Usize N) { return ((N + ALICE_ARENA_ALIGNMENT - 1) & ~(Usize)(ALICE_ARENA_ALIGNMENT - 1)); }


struct  Struct__AliceAllocationChunk
{
    Usize Size;
    Usize Capacity;
    AliceAllocationChunk* Next;
    char Data[];
};

struct Struct__AliceAllocationArena
{
    AliceAllocationChunk* HeadChunk;
    Usize DefaultChunk;
};

struct Struct__AliceAllocationArenaMark
{
    AliceAllocationChunk* Chunk;
    Usize Size;
};

AliceAllocationArena* NewAllocationArena(Usize Size);
AliceAllocationArenaMark NewAlAllocationMark(AliceAllocationArena* Arena);
AliceAllocationChunk* NewAlAllocationChunk();
VoidPointer AllocateAlArena(AliceAllocationArena* Arena, Usize ObjectSize);
VoidPointer ReallocateAlArena(AliceAllocationArena* Arena, VoidPointer Object, Usize NewObjectSize);
Void DeallocateAlArenaFromMark(AliceAllocationArena* Arena, AliceAllocationArenaMark Mark);
Void DeallocateAlArena(AliceAllocationArena* Arena);
Void MassDeallocateAlArena(AliceAllocationArena* Arena);
VoidPointer AlAllocate(Usize ObjectSize);
VoidPointer AlReallocate(VoidPointer Object, Usize OldObjectSize, Usize ObjectSize);
Void AlDeallocate(VoidPointer Object);
Void AlFreeAll();


// Helpers
extern AliceAllocationArenaMark MainMarkStack[ALICE_MAIN_MARK_STACK_SIZE];
extern Usize MainMarkStackPointer;

#define QMark {MainMarkStack[MainMarkStackPointer] = NewAlAllocationMark(MainArena);MainMarkStackPointer++;}
#define QUnmark {if (MainMarkStackPointer > 0) {DeallocateAlArenaFromMark(MainArena, MainMarkStack[MainMarkStackPointer - 1]);MainMarkStackPointer--;}}
#endif
