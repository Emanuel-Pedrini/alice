#include "Headers/AliceDevelopmentTypes.h"

#define AlString_InitialCapacity (16)
#define AlVector_StandardSize (16)
#define AlVector_SizeEquation(x) (((x + 1) * 3))
#define AlString_ConversionSize (64)
#define AlDictionary_ResizeLimit (0.75)
#define AlDictionary_InitialCapacity (16)

Void DropAlString(void* AlString)
{

}

AliceString* NewAlString()
{
    AliceString* AlString = AlAllocate(sizeof(AliceString));
    if(AlString == NULL) return NULL;
    AlString -> SSize = 0;
    AlString -> SCapacity = AlString_InitialCapacity;
    AlString -> Chars = AlAllocate(AlString -> SCapacity);
    AlString -> Chars[0] = '\0';
    return AlString;
}

AliceString* AlStringFrom(CString Source)
{
    AliceString* AlString = NewAlString();
    AppendAlString(AlString, Source);
    return AlString;
}

AliceString* ConcatenateAlString(Usize Qtd, ...)
{
    va_list Arguments;
    va_start(Arguments, Qtd);
    AliceString* AlString = NewAlString();
    for (int Interator = 0; Interator < Qtd; Interator++)
    {
        AliceString* StringElement = va_arg(Arguments, AliceString*);
        AppendAlString(AlString, StringElement -> Chars);
    }
    va_end(Arguments);
    return AlString;
}

AliceString* JoinAlString(CString Separator, Usize Qtd, ...)
{
    va_list Arguments;
    va_start(Arguments, Qtd);
    AliceString* AlString = NewAlString();
    for (int Interator = 0; Interator < Qtd; Interator++)
    {
        if (Interator == Qtd - 1)
        {
            AliceString* StringElement = va_arg(Arguments, AliceString*);
            AppendAlString(AlString, StringElement -> Chars);
        }
        else
        {
            AliceString* StringElement = va_arg(Arguments, AliceString*);
            AppendAlString(AlString, StringElement -> Chars);
            AppendAlString(AlString, Separator);
        }
    }
    va_end(Arguments);
    return AlString;
}

AliceString* IntToString(long int N)
{
    char Buffer[128];
    snprintf(Buffer, sizeof(Buffer), "%d", N);
    return AlStringFrom(Buffer);
}

AliceString* FloatToString(double N)
{
    char Buffer[128];
    snprintf(Buffer, sizeof(Buffer), "%f", N);
    return AlStringFrom(Buffer);
}

long int StringToInt(AliceString* AlString, Usize Base)
{
    char* EndPointer;
    long int Number = strtol(AlString -> Chars, &EndPointer, Base);
    if (AlString -> Chars != EndPointer)
    {
        return Number;
    }
    return 0;
}

double StringToDouble(AliceString* AlString)
{
    char* EndPointer;
    double Number = strtod(AlString -> Chars, &EndPointer);
    if (AlString -> Chars != EndPointer)
    {
        return Number;
    }
    return 0; 
}

Void AppendAlString(AliceString* AlString, CString Source)
{
    Usize SourceLen = strlen(Source);
    Usize PretendedSize = (AlString -> SSize + SourceLen) + 1;
    if (PretendedSize >= AlString -> SCapacity)
    {
        Usize NewCapacity = ((PretendedSize * 2) + 1);
        QMark
        char* NewElements = AlReallocate(AlString -> Chars, AlString -> SCapacity * sizeof(char), NewCapacity * sizeof(char));
        if (NewElements == NULL)
        {
            QUnmark
            return;
        }
        AlString -> Chars = NewElements;
        AlString -> SCapacity = NewCapacity;
    }
    for (int Interator = 0; Source[Interator] != '\0'; Interator++)
    {
        char CharInterator = Source[Interator];
        AlString -> Chars[AlString -> SSize] = CharInterator;
        AlString -> SSize = AlString -> SSize + 1;
    }
    AlString -> Chars[AlString -> SSize] = '\0';
}

AliceVector* NewAlVector(Usize ElementSize)
{
    AliceVector* AlVector = AlAllocate(sizeof(AliceVector));
    AlVector -> VElements = NULL;
    AlVector -> ESize = ElementSize;
    AlVector -> VSize = 0;
    AlVector -> VCapacity = 0;
    return AlVector;
}

AliceString* ConversionToString__AliceVector(AliceVector* AlVector)
{
    return NULL;
}

Void AddCharAlString(AliceString* AlString, const char Character)
{
    Usize SourceLen = 1;
    Usize PretendedSize = (AlString -> SSize + SourceLen) + 1;
    if (PretendedSize >= AlString -> SCapacity)
    {
        Usize NewCapacity = ((PretendedSize * 2) + 1);
        QMark
        char* NewElements = AlReallocate(AlString -> Chars, AlString -> SCapacity * sizeof(char), NewCapacity * sizeof(char));
        if (NewElements == NULL)
        {
            QUnmark
            return;
        }
        AlString -> Chars = NewElements;
        AlString -> SCapacity = NewCapacity;
    }
    AlString -> Chars[AlString -> SSize] = Character;
    AlString -> SSize = AlString -> SSize + 1;
    AlString -> Chars[AlString -> SSize] = '\0';
}

Bool AlStringCompare(AliceString* AlString, AliceString* AlStringSource)
{
    if (strcmp(AlString -> Chars, AlStringSource -> Chars) == 0) return True;
    return False;
}
AliceVector* AlVectorWithCapacity(Usize ElementSize, Usize Capacity)
{
    AliceVector* AlVector = AlAllocate(sizeof(AliceVector));
    AlVector -> VElements = calloc(Capacity, ElementSize);
    AlVector -> ESize = ElementSize;
    AlVector -> VSize = 0;
    AlVector -> VCapacity = Capacity;
    return AlVector;
}

Void ResizeAlVector(AliceVector* AlVector, Usize NewSize)
{
    if (AlVector -> VSize > NewSize) return;
    QMark
    VoidPointer NewElements = AlReallocate(
        AlVector -> VElements, 
        AlVector -> VSize * AlVector -> ESize, 
        NewSize * AlVector -> ESize);
    if (NewElements == NULL)
    {
        QUnmark
        return;
    }
    AlVector -> VElements = NewElements;
    AlVector -> VCapacity = NewSize;
}

Void PushAlVector(AliceVector* AlVector, VoidPointer Element)
{
    if (AlVector -> VSize >= AlVector -> VCapacity)
    {
        Usize NewCapacity = AlVector -> VSize <= 0 ? AlVector_StandardSize : AlVector_SizeEquation(AlVector -> VCapacity);
        QMark
        VoidPointer NewElements = AlReallocate(AlVector -> VElements, AlVector -> VSize * AlVector -> ESize, NewCapacity * AlVector -> ESize);
        if (NewElements == NULL)
        {
            QUnmark
            return;
        }
        AlVector -> VElements = NewElements;
        AlVector -> VCapacity = NewCapacity;
    }
    char* Destination = (char*)AlVector -> VElements + AlVector -> VSize * AlVector -> ESize;
    memcpy(Destination, Element, AlVector -> ESize);
    AlVector -> VSize = AlVector -> VSize + 1;
}

VoidPointer PopAlVector(AliceVector* AlVector)
{
    Usize AlVectorSize = AlVector -> VSize - 1;
    VoidPointer Element = GetAlVector(AlVector, AlVectorSize);
    AlVector -> VSize = AlVector -> VSize - 1;
    return Element;
}

VoidPointer GetAlVector(AliceVector* AlVector, Usize Index)
{
    return (char*)AlVector -> VElements + Index * AlVector -> ESize;
}

Void MultiplePushAlVector(AliceVector* AlVector, Usize Qtd, ...)
{
    va_list Arguments;
    va_start(Arguments, Qtd);
    for (int Interator = 0; Interator < Qtd; Interator++)
    {
        PushAlVector(AlVector, va_arg(Arguments, void*));
    }
    va_end(Arguments);
}

Void InsertAlVector(AliceVector* AlVector, VoidPointer Element, Usize Index)
{
    char* Destination = (char*)AlVector -> VElements + Index * AlVector -> ESize;
    if (Index >=  AlVector -> VSize) 
    {
        Usize NewSize = (Usize)(Index * 2 + 1);
        ResizeAlVector(AlVector, NewSize);
        AlVector -> VSize = NewSize;
    }
    memcpy(Destination, Element, AlVector -> ESize);
}

Void HardInsertAlVector(AliceVector* AlVector, VoidPointer Element, Usize Index)
{
    char* Destination = (char*)AlVector -> VElements + Index * AlVector -> ESize;
    memcpy(Destination, Element, AlVector -> ESize);
}


AliceListNode* NewAlListNode(void* Element, AliceListNode* Previous, AliceListNode* Next)
{
    AliceListNode* Node = AlAllocate(sizeof(AliceListNode));
    Node -> Element = AlAllocate(sizeof(Element));
    memcpy(Node -> Element, Element, sizeof(Element));
    Node -> Next = Next;
    Node -> Previous = Previous;
    return Node;
}

AliceListNode* AlListNodeContaining()
{

}

AliceList* NewAlList()
{
    AliceList* List = AlAllocate(sizeof(AliceList));
    List -> FirstElement = NULL;
    List -> LastElement = NULL;
    return List;
}

Void AlListAppend(AliceList* List, void* Element)
{
    AliceListNode* Node = NewAlListNode(Element, List -> LastElement, NULL);
    if (List -> FirstElement == NULL)
    {
        List -> FirstElement = Node;
        List -> LastElement = Node;
    }
    else 
    {
        List -> LastElement -> Next = Node;
     List -> LastElement = Node;
    }
}

AliceStack* NewAlStack(Usize ElementSize)
{
    AliceStack* Stack = AlAllocate(sizeof(AliceStack));
    Stack -> Elements = NewAlVector(ElementSize);
    Stack -> Pointer = 0;
    return Stack;
}

Void PushAlStack(AliceStack* Stack, VoidPointer Element)
{
    PushAlVector(Stack -> Elements, Element);
    Stack -> Pointer++;
}

VoidPointer PopAlStack(AliceStack* Stack)
{
    VoidPointer Element = PopAlVector(Stack -> Elements);
    Stack -> Pointer--;
    return Element;
}

AliceVector* MultiplePopAlStack(AliceStack* Stack, Usize Quantity)
{
    AliceVector* PoppedElements = NewAlVector(Stack -> Elements -> ESize);
    if (Quantity > Stack -> Elements -> VSize)
    {
        return NULL;
    }

    for (int PopQ = 0; PopQ < Quantity; PopQ++)
    {
        VoidPointer Element = PopAlStack(Stack);
        PushAlVector(PoppedElements, Element);
    }
    return PoppedElements;
}

VoidPointer LookAlStack(AliceStack* Stack)
{
    return GetAlVector(Stack -> Elements, Stack -> Pointer - 1);
}

VoidPointer DeepLookAlStack(AliceStack* Stack, Usize Depth)
{
    Usize Index = Stack -> Pointer - Depth < 0 ? 0 : Stack -> Pointer - Depth;
    return GetAlVector(Stack -> Elements, (Usize)Index);
}

AliceDictionary* NewAlDictionary(Usize ValueSize)
{
    AliceDictionary* AlDictionary = AlAllocate(sizeof(AliceDictionary));
    AlDictionary -> Keys = AlVectorWithCapacity(sizeof(AliceString), AlDictionary_InitialCapacity);
    AlDictionary -> Values = AlVectorWithCapacity(ValueSize, AlDictionary_InitialCapacity);
    AlDictionary -> Size = 0;
    return AlDictionary;
}

Usize HashCodeFromString(AliceString* Key)
{
    Usize KeySize = Key -> SSize;
    Usize HashCode = 0;
    for (Usize Interator = 0;
        Interator < Key -> SSize;
        Interator++)
    {
        Usize CharacterN = KeySize - Interator;
        uint8_t Character = (uint8_t)Key -> Chars[Interator];
        Usize Hash = (Usize)(Character * pow(31, CharacterN));
        HashCode += Hash;
    }
    return HashCode;
}

Usize IndexFromStringAlDictionary(AliceDictionary* AlDictionary, AliceString* Key)
{
    return HashCodeFromString(Key) % (AlDictionary -> Keys -> VCapacity);
}

Bool NewElementAlDictionary(AliceDictionary* AlDictionary, AliceString* Key, VoidPointer Value)
{
    if (AlDictionary -> Size >= (Usize)(AlDictionary -> Keys -> VCapacity * AlDictionary_ResizeLimit))
    {
        AlDictionary -> Size = 0;
        AliceVector* OldKeys = AlDictionary -> Keys;
        AliceVector* OldValues = AlDictionary -> Values;
        AliceVector* NewKeys = AlVectorWithCapacity(OldKeys -> ESize, AlDictionary -> Keys -> VCapacity * 2);
        AliceVector* NewValues = AlVectorWithCapacity(OldValues -> ESize, AlDictionary -> Values -> VCapacity * 2);
        AlDictionary -> Keys = NewKeys;
        AlDictionary -> Values = NewValues;

        for (
            Usize Interator = 0;
            Interator < OldKeys -> VCapacity;
            Interator++)
        {
            AliceString* OldKey = GetAlVector(OldKeys, Interator);
            VoidPointer OldValue = GetAlVector(OldValues, Interator);
            if (OldKey != NULL && OldKey -> Chars != NULL) 
            {
                NewElementAlDictionary(AlDictionary, OldKey, OldValue);
            }
        }
    }
    Usize KVIndex = IndexFromStringAlDictionary(AlDictionary, Key);
    AliceString* ExistingKey = GetAlVector(AlDictionary -> Keys, KVIndex);
    Bool Flag = False;
    if (ExistingKey -> Chars == NULL) Flag = True;
    else if (AlStringCompare(ExistingKey, Key)) Flag = False;
    if (Flag) 
    {
        HardInsertAlVector(AlDictionary -> Keys, Key, KVIndex);
        HardInsertAlVector(AlDictionary -> Values, Value, KVIndex);
        AlDictionary -> Size += 1;
    }
    return Flag;
}

VoidPointer GetAlDictionary(AliceDictionary* AlDictionary, AliceString* Key)
{
    if (Key == NULL) return NULL;
    Usize Index = IndexFromStringAlDictionary(AlDictionary, Key);
    if (AlDictionaryContains(AlDictionary, Key)) return GetAlVector(AlDictionary -> Values, Index);
    return NULL;
}

Void MultipleNewElementsAlDictionary(AliceDictionary* AlDictionary, Usize Qtd, ...)
{
    if (!(Qtd % 2 == 0)) return;
    va_list Arguments;
    va_start(Arguments, Qtd);
    for (Usize Interator = 0; Interator < Qtd / 2; Interator++)
    {
        AliceString* Key = va_arg(Arguments, AliceString*);
        VoidPointer* Value = va_arg(Arguments, VoidPointer);
        NewElementAlDictionary(AlDictionary, Key, Value);
    }
    va_end(Arguments);
}

AliceDictionary* NewAlDictionaryWithElements(Usize ValueSize, Usize Qtd, ...)
{
    AliceDictionary* AlDictionary = NewAlDictionary(ValueSize);
    if (!(Qtd % 2 == 0)) return NULL;
    va_list Arguments;
    va_start(Arguments, Qtd);
    for (Usize Interator = 0; Interator < Qtd / 2; Interator++)
    {
        AliceString* Key = va_arg(Arguments, AliceString*);
        VoidPointer* Value = va_arg(Arguments, VoidPointer);
        NewElementAlDictionary(AlDictionary, Key, Value);
    }
    va_end(Arguments);
    return AlDictionary;
}

Bool AlDictionaryContains(AliceDictionary* AlDictionary, AliceString* Key)
{
    Usize KVIndex = IndexFromStringAlDictionary(AlDictionary, Key);
    AliceString* ExistingKey = GetAlVector(AlDictionary -> Keys, KVIndex);
    if (ExistingKey -> Chars == NULL) 
        return False;
    if (AlStringCompare(ExistingKey, Key))
        return True;
    return False;
}