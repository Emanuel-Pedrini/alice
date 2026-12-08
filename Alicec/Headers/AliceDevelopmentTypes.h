#ifndef _AliceTypesCLangH_
#define _AliceTypesCLangH_

#ifdef __cplusplus
extern "C" {
#endif

#include "External/Libraries.h"
#include "Headers/AliceMemoryManagement.h"
#include "Headers/Lexer.h"
#include "Headers/ForwardInclude.h"
#include "Headers/ForwardInclude.h"

#define True ((Bool)1)
#define False ((Bool)0)
#define ForIn(V, I, S) for (int I = S ; I < V -> VSize; I++)
#define Max(A, B) ((A) > (B)) ? (A) : (B);
#define AlVector(V, E) AliceVector* V = NewAlVector(sizeof(E));
static int DebugCount = 0;
#define DEBUG(MSG) fprintf(stderr, "[DEBUG(%d)] %s\n", DebugCount, #MSG);DebugCount++;

typedef struct Struct__AliceListNode AliceListNode;
typedef struct Struct__AliceListNode AliceListNode;
typedef struct Struct__AliceList AliceList;
typedef struct Struct__AliceRefCounted AliceRefCounted;
typedef struct Struct__AliceDictionary AliceDictionary;

struct Struct__AliceRefCounted
{
    Bool AlreadyFree;
};

struct Struct__AliceVector
{
    void* VElements;
    Usize VSize;
    Usize VCapacity;
    Usize ESize;
    AliceRefCounted* RefCount;
};

AliceVector* NewAlVector(Usize ElementSize);
AliceVector* AlVectorWithCapacity(Usize ElementSize, Usize Capacity);
Void ResizeAlVector(AliceVector* AlVector, Usize NewSize);
Void PushAlVector(AliceVector* AlVector, VoidPointer Element);
Void MultiplePushAlVector(AliceVector* AlVector, Usize Qtd, ...);
VoidPointer PopAlVector(AliceVector* AlVector);
VoidPointer GetAlVector(AliceVector* AlVector, Usize Index);
AliceString* ConversionToString__AliceVector(AliceVector* AlVector);
Void InsertAlVector(AliceVector* AlVector, VoidPointer Element, Usize Index);
Void HardInsertAlVector(AliceVector* AlVector, VoidPointer Element, Usize Index);

struct Struct__AliceString
{
    char* Chars;
    Usize SSize;
    Usize SCapacity;
    AliceRefCounted* RefCount;
};

AliceString* NewAlString();
AliceString* AlStringFrom(CString Source);
AliceString* ConcatenateAlString(Usize Qtd, ...);
Void AppendAlString(AliceString* AlString, CString Source);
Bool AlStringCompare(AliceString* AlString, AliceString* AlStringSource);
AliceString* JoinAlString(CString Separator, Usize Qtd, ...);
AliceString* FloatToString(double N);
AliceString* IntToString(long int N);
double StringToDouble(AliceString* AlString);
long int StringToInt(AliceString* AlString, Usize Base);
Void DropAlString(void* AlString);
Void AddCharAlString(AliceString* AlString, const char Character);

struct Struct__AliceListNode
{
    VoidPointer Element;
    AliceListNode* Previous;
    AliceListNode* Next;
    AliceRefCounted* RefCount;
};

struct Struct__AliceList
{
    AliceListNode* FirstElement;
    AliceListNode* LastElement;
    AliceRefCounted* RefCount;
};

AliceListNode* NewAlListNode(void* Element, AliceListNode* Previous, AliceListNode* Next);
AliceListNode* AlListNodeContaining();
AliceList* NewAlList();
Void AlListAppend(AliceList* List, void* Element);

struct Struct__AliceStack
{
    Usize Pointer;
    AliceVector* Elements;
    AliceRefCounted* RefCount;
};

AliceStack* NewAlStack(Usize ElementSize);
Void PushAlStack(AliceStack* Stack, VoidPointer Element);
VoidPointer PopAlStack(AliceStack* Stack);
AliceVector* MultiplePopAlStack(AliceStack* Stack, Usize Quantity);
VoidPointer LookAlStack(AliceStack* Stack);
VoidPointer DeepLookAlStack(AliceStack* Stack, Usize Depth);

struct Struct__AliceDictionary
{
    AliceVector* Keys; // Vector<Usize>*
    AliceVector* Values; // Vector<Generic>*
    Usize Size;
};

AliceDictionary* NewAlDictionary(Usize ValueSize);
Usize HashCodeFromString(AliceString* Key);
Usize IndexFromStringAlDictionary(AliceDictionary* AlDictionary, AliceString* Key);
Bool NewElementAlDictionary(AliceDictionary* AlDictionary, AliceString* Key, VoidPointer Value);
VoidPointer GetAlDictionary(AliceDictionary* AlDictionary, AliceString* Key);
Void MultipleNewElementsAlDictionary(AliceDictionary* AlDictionary, Usize Qtd, ...);
AliceDictionary* NewAlDictionaryWithElements(Usize ValueSize, Usize Qtd, ...);
Bool AlDictionaryContains(AliceDictionary* AlDictionary, AliceString* Key);
#ifdef __cplusplus
}
#endif

#endif