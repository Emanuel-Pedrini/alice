#include "Headers/CodeObject.h"
#include "External/Libraries.h"
#include "Headers/Lexer.h"
#include "Headers/ForwardInclude.h"

void IncludeManagementObject(AliceManagementObject* Girl, AliceCodeObject* CodeObject) 
{
    PushAlVector(Girl -> CodeObjects, CodeObject);

    AppendAlString(Girl -> SourceCode, ARCHIVE_MARKER);
    AppendAlString(Girl -> SourceCode, CodeObject -> Name);
    AppendAlString(Girl -> SourceCode, ARCHIVE_MARKER);
    AppendAlString(Girl -> SourceCode, " ");
    AppendAlString(Girl -> SourceCode, CodeObject -> Code);
}

AliceManagementObject* NewAliceManagementObject()
{
    AliceManagementObject* Girl = AlAllocate(sizeof(AliceManagementObject));
    Girl -> CodeObjects = NewAlVector(sizeof(AliceCodeObject));
    Girl -> SourceCode = AlStringFrom("");
    return Girl;
}