#ifndef _SemanticAnalysisH_
#define _SemanticAnalysisH_

#include "Headers/AliceDevelopmentTypes.h"
#include "Headers/AliceTypes.h"
#include "Headers/Parser.h"
#include "Headers/ForwardInclude.h"

#define NoSymbol ((Usize)-1)
#define StandardFloatType &Globalf64
#define StandardIntegerType &Globali32

struct Struct__ScopeObject
{
    AliceType* Type;
    LocalSymbol* Symbol;
};

struct Struct__ScopeContext
{
    Bool Exists;
    ScopeObject* Object;
    LocalSymbol* Symbol;
};

struct Struct__SemanticAnalysisResult
{
    Bool Ok;
};

struct Struct__SemanticAnalyserState
{
    AliceStack* ScopeStack;
    ParserNode* AST;
    ParserNode* Context;
    AliceStack* ReturnStack;
};

SemanticAnalyserState* NewSemanticAnalyserState(ParserNode* AST);
LocalSymbol* NewLocalSymbol(AliceString* Name, AliceType* Type);
SemanticAnalysisResult* AnalyseSemanticAnalyserState(SemanticAnalyserState* AliceState);
ScopeObject* NewScopeObject(AliceType* Type, LocalSymbol* Symbol);

SemanticAnalysisResult* CollectGlobalTypesSemanticAnalyserState(SemanticAnalyserState* AliceState, BodyDeclaration* N);
SemanticAnalysisResult* CollectGlobalFunctionsSemanticAnalyserState(SemanticAnalyserState* AliceState, BodyDeclaration* N);

ScopeContext* LookupSemanticAnalyserState(SemanticAnalyserState* AliceState, AliceString* ScopeObjectName);
static Void AnalyseNode(SemanticAnalyserState* AliceState, ParserNode* N);
static AliceType* AnalyseExpression(SemanticAnalyserState* AliceState, Expression* N);
Bool GetSemanticAnalysisWasSucessfull(SemanticAnalysisResultRef Result);
SemanticAnalysisResultRef NewSemanticAnalysisResult(SemanticAnalyserState* AliceState);
static Void AnalyseMember(SemanticAnalyserState* AliceState, MemberDeclaration* N);
#endif