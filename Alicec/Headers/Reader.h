#ifndef _ReaderH_
#define _ReaderH_

#include "Headers/AliceMemoryManagement.h"
#include "Headers/AliceDevelopmentTypes.h"
#include "Headers/ForwardInclude.h"

#define AliceFileSuffix ".al"
#define AliceTargetCompilationPathPrefix "--out="
#define AliceMultipleIncludeSuffix "*.al"
#define AliceCompilationFlagPrefix "--"

struct Struct__AliceCompilationAttributesReader
{
    Usize Pointer;
    Usize ArgumentsCount;
    CString* Arguments;
    AliceManagementObject* ManagementObject;
    AliceCompilationAttributes* Attributes;
};

struct Struct__AliceCompilationAttributes 
{
    AliceVector* Specifications;
    AliceString* TargetArchive;
    AliceVector* Flags;
    AliceDictionary* FlagValues;
    AliceVector* Paths;
};

AliceCompilationAttributesReader* NewAliceCompilationReader();
AliceCompilationAttributes* NewAliceCompilationAttributes();

AliceManagementObject* ManageCompilationObject(AliceCompilationAttributesReader* AttributesReader);
AliceCompilationAttributes* ReadCompilationAttributes(AliceCompilationAttributesReader* AttributesReader, const int NumberOfArguments, CString* Arguments);

Bool ReadCompilationPaths(AliceCompilationAttributesReader* AttributesReader);

Void ReadAliceSourceFile(AliceCompilationAttributesReader* AttributesReader, CString Argument);
Void ReadMultipleAliceSourceFile(AliceCompilationAttributesReader* AttributesReader, CString Argument);
Void ReadCompilationFlagCReader(AliceCompilationAttributesReader* AttributesReader, CString Argument);
Void ReadCompilationTargetPathCReader(AliceCompilationAttributesReader* AttributesReader, CString Argument);

#endif