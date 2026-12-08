#ifndef _ArraySortsH_
#define _AraySortsH_
#include "Headers/AliceDevelopmentTypes.h"
Dsize* InsertionSort(Dsize* Array, Usize ArraySize);
Dsize* BubbleSort(Dsize* Array, Usize ArraySize);
Dsize* DinahSort(Dsize* Array, Usize ArraySize);

AliceString* ConversionToString__DsizeArray(Dsize* Array, Usize ArraySize);
#endif