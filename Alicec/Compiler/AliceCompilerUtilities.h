#ifndef ALICE_COMPILER_UTILITIES__
#define ALICE_COMPILER_UTILITIES__

#include "External/Libraries.h"
#include "Headers/AliceDevelopmentTypes.h"
#include "Headers/AliceMemoryManagement.h"
#include "Headers/CodeObject.h"
#include "Headers/ArchiveManager.h"
#include "Headers/AliceTypes.h"
#include "Headers/ForwardInclude.h"

typedef enum Enum__AliceCodeContextKind
{
    AlContext_Line = -1,
    AlContext_Block = 1
} AliceCodeContextKind;

struct Struct__AliceCompilerResult
{
    Bool Ok;
    AliceString* RLiteral;
};

union Union__AliceCodeContent
{
    AliceCodeLine* Line;
    AliceCodeBlock* Block;
};

struct Struct__AliceCodeContext
{
    AliceCodeContextKind Kind;
    AliceCodeContent Content;
};

struct Struct__AliceCodeLine
{
    AliceString* Content;
};

struct Struct__AliceCodeFormat
{
    AliceString* Content;
};

struct Struct__AliceCodeBlock
{
    AliceVector* CodeLines; // Vector<AliceCodeContext*>*
    Usize LineCount;
    Usize BlockCount;
    Bool HasFormat;
    AliceCodeFormat* OpenFormat;
    AliceCodeFormat* CloseFormat;
    AliceCodeFormat* LineFormat;
};

struct Struct__AliceCodeWritter
{
    Usize Pointer;
    AliceString* TargetPath;
    AliceVector* WriteContent;
    AliceCodeBlock* CurrentBlock;
};

AliceCodeWritter* NewAliceCodeWritter(CString TargetPath);
AliceCodeLine* NewCodeLine(CString Literal);
AliceCodeBlock* NewCodeBlock();
AliceCodeContext* NewCodeContext(AliceCodeContextKind Kind, VoidPointer Content);
AliceCodeFormat* NewCodeFormat(CString Literal);
AliceCompilerResult* NewAliceCompilerResult(Bool Ok, AliceString* Literal);

Bool NewCodeBlockLine(AliceCodeBlock* Block, AliceCodeLine* Line);
Bool NewCodeBlockBlock(AliceCodeBlock* Block, AliceCodeBlock* OtherBlock);
Bool NewCodeWriterBlock(AliceCodeWritter* Writter, AliceCodeBlock* Block);
Bool NewAliceCodeWritterLine(AliceCodeWritter* Writter, AliceCodeLine* Line);
AliceCodeBlock* NewCodeBlockFormatted(CString OpenFormat, CString CloseFormat);
Bool GetCompilationWasSucessfull(AliceCompilerResult* Result);
AliceString* CodeGenerateCodeWritter(AliceCodeWritter* Writter);
AliceString* GetCodeByContext(AliceCodeWritter* Writter, AliceCodeContext* Context);
Bool CodeWrite(AliceCodeWritter* Writter);
#endif