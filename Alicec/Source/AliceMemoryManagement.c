#include "Headers/AliceMemoryManagement.h"

AliceAllocationArena* MainArena = NULL;
AliceAllocationArenaMark MainMarkStack[ALICE_MAIN_MARK_STACK_SIZE];
Usize MainMarkStackPointer = 0;

#define MainAreaStandardSize (1024 << 6)

AliceAllocationArena* NewAllocationArena(Usize Size)
{
    AliceAllocationArena* Arena = malloc(sizeof(AliceAllocationArena));
    Arena -> DefaultChunk = Size;
    Arena -> HeadChunk = NULL;
    return Arena;
}

AliceAllocationArenaMark NewAlAllocationMark(AliceAllocationArena* Arena)
{
    AliceAllocationChunk* Head = Arena -> HeadChunk;
    AliceAllocationArenaMark Mark = {Head, Head ? Head -> Size : 0};
    return Mark;
}

AliceAllocationChunk* NewAlAllocationChunk()
{

}

VoidPointer AllocateAlArena(AliceAllocationArena* Arena, Usize ObjectSize)
{
    ObjectSize = ArenaAlignment(ObjectSize);
    AliceAllocationChunk* Head = Arena -> HeadChunk;
    if (Head == NULL || Head -> Size + ObjectSize > Head -> Capacity)
    {
        Usize Capacity = ObjectSize > Arena -> DefaultChunk ? ObjectSize : Arena -> DefaultChunk;
        AliceAllocationChunk* NewHead = malloc(sizeof(AliceAllocationChunk) + Capacity);
        if (NewHead == NULL) return NULL;
        NewHead -> Next = Head;
        NewHead -> Size = 0;
        NewHead -> Capacity = Capacity;
        Arena -> HeadChunk = NewHead;
        Head = NewHead;
    }
    VoidPointer Pointer = Head -> Data + Head -> Size;
    memset(Pointer, 0, ObjectSize);
    Head -> Size += ObjectSize;
    return Pointer;
}

Void DeallocateAlArena(AliceAllocationArena* Arena)
{
    AliceAllocationArenaMark HerculesMark = {NULL, 0};
    DeallocateAlArenaFromMark(Arena, HerculesMark);
}

Void DeallocateAlArenaFromMark(AliceAllocationArena* Arena, AliceAllocationArenaMark Mark)
{
    while (Arena -> HeadChunk != Mark.Chunk)
    {
        AliceAllocationChunk* HydraHead = Arena -> HeadChunk;
        Arena -> HeadChunk = HydraHead -> Next;
        free(HydraHead);
    }
    if (Arena -> HeadChunk) Arena -> HeadChunk -> Size = Mark.Size;
}

Void MassDeallocateAlArena(AliceAllocationArena* Arena)
{

}

VoidPointer AlAllocate(Usize ObjectSize)
{
    if (MainArena == NULL) MainArena = NewAllocationArena(MainAreaStandardSize);
    VoidPointer Pointer = AllocateAlArena(MainArena, ObjectSize);
    return Pointer;
}

VoidPointer AlReallocate(VoidPointer Object, Usize OldObjectSize, Usize ObjectSize)
{
    if (MainArena == NULL) MainArena = NewAllocationArena(MainAreaStandardSize);
    VoidPointer NewPointer = AllocateAlArena(MainArena, ObjectSize);
    if (NewPointer != NULL && Object != NULL) memcpy(NewPointer, Object, OldObjectSize < ObjectSize ? OldObjectSize : ObjectSize);
    return NewPointer;
}


Void AlDeallocate(VoidPointer Object)
{

}

Void AlFreeAll()
{
    DeallocateAlArena(MainArena);
}