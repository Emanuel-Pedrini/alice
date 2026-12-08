#include "Utilities/AliceDevArraySortsTools.h"

Dsize* InsertionSort(Dsize* Array, Usize ArraySize)
{
    for 
    (
        Usize Interator = 1;
        Interator < ArraySize;
        Interator++
    )
    {
        Dsize Key = Array[Interator];
        Usize HelperInterator = Interator;
        while (HelperInterator > 0 && Array[HelperInterator - 1] > Key)
        {
            Array[HelperInterator] = Array[HelperInterator - 1];
            HelperInterator--;
        }
        Array[HelperInterator] = Key;
    }
    Dsize* ArrayPointerCopy = Array;
    return ArrayPointerCopy;
}

Dsize* BubbleSort(Dsize* Array, Usize ArraySize)
{

}

AliceString* ConversionToString__DsizeArray(Dsize* Array, Usize ArraySize)
{
    AliceString* Result = AlStringFrom("[ ");
    for (Usize Interator = 0;
        Interator < ArraySize;
        Interator++)
    {
        char Buffer[32];
        snprintf(Buffer, sizeof(Buffer), "%d", Array[Interator]);
        AppendAlString(Result, Buffer);
        if (Interator + 1 < ArraySize) AppendAlString(Result, " , ");
    }
    AppendAlString(Result, " ]");
    return Result;
}

