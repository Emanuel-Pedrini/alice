#include "External/Libraries.h"
#include "Headers/ArchiveManager.h"
#include "Headers/CStringUtils.h"
#include "Headers/InterpreterConstants.h"
#include "Headers/Lexer.h"
#include "Headers/Reader.h"
#include "Headers/Lexer.h"

AliceCompilationAttributesReader* NewAliceCompilationReader()
{
    AliceCompilationAttributesReader* CAttributesReader = AlAllocate(sizeof(AliceCompilationAttributesReader));
    CAttributesReader -> Arguments = NULL;
    CAttributesReader -> ArgumentsCount = 0;
    CAttributesReader -> Pointer = 0;
    CAttributesReader -> Attributes = NewAliceCompilationAttributes();
    CAttributesReader -> ManagementObject = NewAliceManagementObject();
    return CAttributesReader;
}

AliceCompilationAttributes* NewAliceCompilationAttributes()
{
    AliceCompilationAttributes* CAttributes = AlAllocate(sizeof(AliceCompilationAttributes));
    CAttributes -> Paths = NewAlVector(sizeof(AliceString*));
    CAttributes -> Specifications = NewAlVector(sizeof(Placeholder));
    CAttributes -> Flags = NewAlVector(sizeof(CString));
    CAttributes -> FlagValues = NewAlDictionary(sizeof(AliceString*));
    CAttributes -> TargetArchive = NULL;
    return CAttributes;
}

static char* CStringWithoutInitialSymbols(CString Source)
{
    Usize Size =  strlen(Source);
    Usize Length = 0;
    for (; Source[Length] != '\0' && !IsIdentifierChar(Source[Length]); Length++){};
    return Substring(Source, Length, Size);
}

Void ReadCompilationTargetPathCReader(AliceCompilationAttributesReader* AttributesReader, CString Argument)
{
    AttributesReader -> Attributes -> TargetArchive = AlStringFrom(CStringWithoutInitialSymbols(Argument));
}

Void ReadCompilationFlagCReader(AliceCompilationAttributesReader* AttributesReader, CString Argument)
{
    char* FlagTotal = CStringWithoutInitialSymbols(Argument);
    int Size = strlen(FlagTotal);
    int i = 0;
    for (; FlagTotal[i] != '=' && FlagTotal[i] != '\0'; i++){}
    
    AliceString* FlagName = AlStringFrom(Substring(FlagTotal, 0, i));
    AliceString* FlagValue = AlStringFrom(FlagTotal[i] == '=' ? (FlagTotal + i + 1) : "");

    if (AlStringCompare(FlagName, AlStringFrom("out"))) AttributesReader -> Attributes -> TargetArchive = FlagValue;

    PushAlVector(AttributesReader -> Attributes -> Flags, FlagName);
    NewElementAlDictionary(AttributesReader -> Attributes -> FlagValues, FlagName, FlagValue);
}

Void ReadAliceSourceFile(AliceCompilationAttributesReader* AttributesReader, CString Argument)
{
    AliceString* NewPath = AlStringFrom(Argument);
    PushAlVector(AttributesReader -> Attributes -> Paths, NewPath);
}
Void ReadMultipleAliceSourceFile(AliceCompilationAttributesReader* AttributesReader, CString Argument)
{
    int SuffixSize = strlen(AliceMultipleIncludeSuffix);
    int ArgSize = strlen(Argument);
    int Offset = 1;
    char Last = Argument[ArgSize - (SuffixSize + 1)];
    Bool IsSeparator = ((Last == '\\') || (Last == '/'));
    if (Last && IsSeparator)
    {
        char* OnlyPath = Substring(Argument, 0, ArgSize - (SuffixSize + Offset));
        AliceVector* Buffer = NewAlVector(sizeof(AliceString*));
        ListDirectory(OnlyPath, ".al", Buffer);
        for (int i = 0;i < Buffer -> VSize;i++)
        {
            char* SourceFile = ((AliceString*)GetAlVector(Buffer, i)) -> Chars;
            ReadAliceSourceFile(AttributesReader, SourceFile);
        }
    }
}

AliceCompilationAttributes* ReadCompilationAttributes(AliceCompilationAttributesReader* AttributesReader, const int NumberOfArguments, CString* Arguments)
{
    AttributesReader -> Arguments = Arguments;
    AttributesReader -> ArgumentsCount = NumberOfArguments;
    for (Usize Interator = 1;
        Interator < AttributesReader -> ArgumentsCount;
        Interator++)
    {
        CString Argument = AttributesReader -> Arguments[Interator];
        if (CStringStartsWith(Argument, AliceCompilationFlagPrefix))
        {
            ReadCompilationFlagCReader(AttributesReader, Argument);
        }
        else if (CStringEndsWith(Argument, AliceMultipleIncludeSuffix))
        {
            ReadMultipleAliceSourceFile(AttributesReader, Argument);
        }
        else if (CStringEndsWith(Argument, AliceFileSuffix))
        {
            ReadAliceSourceFile(AttributesReader, Argument);
        }
    }
    return AttributesReader -> Attributes;
}

Bool ReadCompilationPaths(AliceCompilationAttributesReader* AttributesReader)
{
    AliceVector* CompilationPaths = AttributesReader -> Attributes -> Paths;
    for (Usize Interator = 0; Interator < CompilationPaths -> VSize; Interator++)
    {
        AliceString* NewPath = (AliceString*)(GetAlVector(CompilationPaths, Interator));
        AliceCodeObject* NewCode = OpenAliceFile(NewPath -> Chars);
        if (NewCode == NULL) return False;
        IncludeManagementObject(AttributesReader -> ManagementObject, NewCode);
    }
    return True;
}

AliceManagementObject* ManageCompilationObject(AliceCompilationAttributesReader* AttributesReader)
{
    ReadCompilationPaths(AttributesReader);
    return AttributesReader -> ManagementObject;
}