#include "Compiler/AliceCompilerUtilities.h"
AliceCodeWritter* NewAliceCodeWritter(CString TargetPath)
{
    AliceCodeWritter* CWritter = AlAllocate(sizeof(AliceCodeWritter));
    CWritter -> Pointer = 0;
    CWritter -> TargetPath = AlStringFrom(TargetPath);
    CWritter -> WriteContent = NewAlVector(sizeof(AliceCodeBlock));
    CWritter -> CurrentBlock = NewCodeBlock();
    return CWritter;
}

AliceCodeContext* NewCodeContext(AliceCodeContextKind Kind, VoidPointer Content)
{
    AliceCodeContext* CContext = AlAllocate(sizeof(AliceCodeContext));
    CContext -> Kind = Kind;
    switch (CContext -> Kind)
    {
        case AlContext_Line: { CContext->Content.Line = ((AliceCodeLine*)Content); break;}
        case AlContext_Block: { CContext->Content.Block = ((AliceCodeBlock*)Content); break;}
    }
    return CContext;
}

AliceCodeLine* NewCodeLine(CString Literal)
{
    AliceCodeLine* CLine = AlAllocate(sizeof(AliceCodeLine));
    CLine -> Content = AlStringFrom(Literal);
    return CLine;
}

AliceCodeBlock* NewCodeBlock()
{
    AliceCodeBlock* CBlock = AlAllocate(sizeof(AliceCodeBlock));
    CBlock -> CloseFormat = NULL;
    CBlock -> OpenFormat = NULL;
    CBlock -> LineFormat = NULL;
    CBlock -> HasFormat = False;
    CBlock -> LineCount = 0;
    CBlock -> BlockCount = 0;
    CBlock -> CodeLines = NewAlVector(sizeof(AliceCodeContext));
    return CBlock;
}

Bool NewCodeBlockLine(AliceCodeBlock* Block, AliceCodeLine* Line)
{
    PushAlVector(Block -> CodeLines, NewCodeContext(AlContext_Line, Line));
    Block -> LineCount++;
}

Bool NewCodeBlockBlock(AliceCodeBlock* Block, AliceCodeBlock* OtherBlock)
{
    PushAlVector(Block -> CodeLines, NewCodeContext(AlContext_Block, OtherBlock));
    Block -> BlockCount++;
}

Bool NewCodeWriterBlock(AliceCodeWritter* Writter, AliceCodeBlock* Block)
{
    PushAlVector(Writter -> WriteContent, Block);
}

Bool NewAliceCodeWritterLine(AliceCodeWritter* Writter, AliceCodeLine* Line)
{
    AliceCodeBlock* TemporaryBlock = NewCodeBlock();
    NewCodeBlockLine(TemporaryBlock, Line);
    NewCodeWriterBlock(Writter, TemporaryBlock);
    Writter -> CurrentBlock = TemporaryBlock;
}

AliceCodeFormat* NewCodeFormat(CString Literal)
{
    AliceCodeFormat* CFormat = AlAllocate(sizeof(AliceCodeFormat));
    CFormat -> Content = AlStringFrom(Literal);
    return CFormat;
}

AliceCodeBlock* NewCodeBlockFormatted(CString OpenFormat, CString CloseFormat)
{
    AliceCodeBlock* Block = NewCodeBlock();
    Block -> OpenFormat = NewCodeFormat(OpenFormat);
    Block -> CloseFormat = NewCodeFormat(CloseFormat);
    return Block;
}

AliceString* GetCodeByContext(AliceCodeWritter* Writter, AliceCodeContext* Context)
{
    AliceString* Result = AlStringFrom("");
    switch (Context -> Kind)
    {
        case AlContext_Line:
            AppendAlString(Result, Context -> Content.Line -> Content -> Chars);
            break;
        case AlContext_Block:
            if (Context -> Content.Block -> OpenFormat != NULL) AppendAlString(Result, Context -> Content.Block -> OpenFormat -> Content -> Chars);
            for (
                Usize Interator = 0;
                Interator < Context -> Content.Block -> CodeLines -> VSize;
                Interator += 1
            )
            {
                AliceCodeContext* Child = (AliceCodeContext*)GetAlVector(Context -> Content.Block -> CodeLines, Interator);
                AliceString* ChildResult = (AliceString*)GetCodeByContext(Writter, Child);
                AppendAlString(Result, ChildResult -> Chars);
            }
            if (Context -> Content.Block -> CloseFormat != NULL) AppendAlString(Result, Context -> Content.Block -> CloseFormat -> Content -> Chars);
            break;
    }
    return Result;
}

Bool CodeWrite(AliceCodeWritter* Writter)
{
    AliceString* StringWrite = CodeGenerateCodeWritter(Writter);
    AliceFileWrite(Writter -> TargetPath -> Chars, StringWrite -> Chars, "w");
}

AliceString* CodeGenerateCodeWritter(AliceCodeWritter* Writter)
{
    AliceString* StringWrite = AlStringFrom("");
    for (
        Usize Interator = 0;
        Interator < Writter -> WriteContent -> VSize;
        Interator += 1
    )
    {
        AppendAlString
        (
            StringWrite, 
            GetCodeByContext(Writter, 
                NewCodeContext(AlContext_Block, (AliceCodeBlock*)GetAlVector(Writter -> WriteContent, Interator))
        ) -> Chars);
    }
    return StringWrite;
}

AliceCompilerResult* NewAliceCompilerResult(Bool Ok, AliceString* Literal)
{
    AliceCompilerResult* CResult = AlAllocate(sizeof(AliceCompilerResult));
    CResult -> Ok = Ok;
    CResult -> RLiteral = Literal;
    return CResult; 
}

Bool GetCompilationWasSucessfull(AliceCompilerResult* Result)
{
    return (Result != NULL) && (Result -> Ok) && (Result -> RLiteral != NULL) && (Result -> RLiteral -> SCapacity > 0);
}