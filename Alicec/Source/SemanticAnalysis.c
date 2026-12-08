#include "Headers/SemanticAnalysis.h"



SemanticAnalyserState* NewSemanticAnalyserState(ParserNode* AST)
{
    SemanticAnalyserState* AnalyserS = AlAllocate(sizeof(SemanticAnalyserState));
    AnalyserS -> ScopeStack = NewAlStack(sizeof(AliceDictionary*));
    AnalyserS -> AST = AST;
    AnalyserS -> ReturnStack = NewAlStack(sizeof(AliceType*));
    AnalyserS -> Context = NULL;
    return AnalyserS;
}

SemanticAnalysisResult* CollectGlobalTypesSemanticAnalyserState(SemanticAnalyserState* AliceState, BodyDeclaration* N)
{
}

SemanticAnalysisResult* CollectGlobalFunctionsSemanticAnalyserState(SemanticAnalyserState* AliceState, BodyDeclaration* N)
{
    for (Usize Interator = 0; Interator < N -> BodyStatements -> VSize; Interator++)
    {
        ParserNode* Limb = ((ParserNode*)GetAlVector(N -> BodyStatements, Interator));
        if (Limb -> Type == AsFunctionHead) 
        {
            FunctionHeadDeclaration Declr = Limb -> Declaration.FieldFunctionHead;
            AliceString* Name = Declr.Name;
            AliceType* Type = Declr.ReturnType;
            AliceDictionary* D = (*(AliceDictionary**)GetAlVector(AliceState -> ScopeStack -> Elements, 0));
            NewElementAlDictionary(D, Name, NewScopeObject(Type, NULL));
        }
        else if (Limb -> Type == AsFunctionImpl) 
        {
            FunctionHeadDeclaration* Declr = Limb->Declaration.FieldFunctionImpl.Head;
            AliceString* Name = Declr -> Name;
            AliceType* Type = Declr -> ReturnType;
            AliceDictionary* D = (*(AliceDictionary**)GetAlVector(AliceState -> ScopeStack -> Elements, 0));
            NewElementAlDictionary(D, Name, NewScopeObject(Type, NULL));
        }
    }
}

ScopeContext* NewScopeContext(Bool Exists, ScopeObject* Object)
{
    ScopeContext* TemporaryBuffer = AlAllocate(sizeof(ScopeContext));
    TemporaryBuffer -> Exists = Exists;
    TemporaryBuffer -> Object = Object;
    return TemporaryBuffer;
}

ScopeObject* NewScopeObject(AliceType* Type, LocalSymbol* Symbol)
{
    ScopeObject* TemporaryBuffer = AlAllocate(sizeof(ScopeObject));
    TemporaryBuffer -> Type = Type;
    TemporaryBuffer -> Symbol = Symbol;
    return TemporaryBuffer;
}

static Void RaiseErrorSemanticAnalyserState(SemanticAnalyserState* AliceState)
{

}

ScopeContext* LookupSemanticAnalyserState(SemanticAnalyserState* AliceState, AliceString* ScopeObjectName)
{
    Usize Interator = AliceState -> ScopeStack -> Elements -> VSize;
    while (Interator > 0) 
    {
        AliceDictionary* D = (*(AliceDictionary**)DeepLookAlStack(AliceState -> ScopeStack, Interator));
        if (AlDictionaryContains(D, ScopeObjectName)) return NewScopeContext(True, GetAlDictionary(D, ScopeObjectName));
        Interator--;
    }
    return NewScopeContext(False, NULL);
}

Void SearchAllSemanticAnalyserState(SemanticAnalyserState* AliceState)
{

}

Void StackScopeDictionary(SemanticAnalyserState* AliceState)
{
    AliceDictionary* NewScope = NewAlDictionary(sizeof(ScopeObject));
    PushAlStack(AliceState -> ScopeStack, &NewScope);
}

Void UnstackScopeDictionary(SemanticAnalyserState* AliceState)
{
    PopAlStack(AliceState -> ScopeStack);
}

Void StackScopeObject(SemanticAnalyserState* AliceState, AliceString* Name, ScopeObject* Object)
{
    AliceDictionary* D = (*(AliceDictionary**)LookAlStack(AliceState -> ScopeStack));
    NewElementAlDictionary(D, Name, Object);
}


Void StackReturnType(SemanticAnalyserState* AliceState, AliceType* Type)
{
    PushAlStack(AliceState -> ReturnStack, &Type);
}

Void UnstackReturnType(SemanticAnalyserState* AliceState)
{
    PopAlStack(AliceState -> ReturnStack);
}

LocalSymbol* NewLocalSymbol(AliceString* Name, AliceType* Type)
{
    LocalSymbol* Symbol = AlAllocate(sizeof(LocalSymbol));
    Symbol -> Name = Name;
    Symbol -> Type = Type;
    Symbol -> Slot = NoSymbol;
    return Symbol;
}

SemanticAnalysisResultRef NewSemanticAnalysisResult(SemanticAnalyserState* AliceState)
{
    SemanticAnalysisResultRef SemaAnalysis = AlAllocate(sizeof(SemanticAnalysisResult));
    SemaAnalysis -> Ok = True;
    return SemaAnalysis;
}

SemanticAnalysisResultRef AnalyseSemanticAnalyserState(SemanticAnalyserState* AliceState)
{
    StackScopeDictionary(AliceState);
    CollectGlobalFunctionsSemanticAnalyserState(AliceState, &(AliceState -> AST -> Declaration.FieldBody));
    AnalyseNode(AliceState, AliceState -> AST);
    UnstackScopeDictionary(AliceState);
    return NewSemanticAnalysisResult(AliceState);
}

static Void AnalyseStatements(SemanticAnalyserState* AliceState, BodyDeclaration* N)
{
    for (Usize Interator = 0; Interator < N -> BodyStatements -> VSize; Interator++)
    {
        ParserNode* Limb = ((ParserNode*)GetAlVector(N -> BodyStatements, Interator));
        AnalyseNode(AliceState, Limb);
    }
}
static Void AnalyseBody(SemanticAnalyserState* AliceState, BodyDeclaration* N)
{
    StackScopeDictionary(AliceState);
    AnalyseStatements(AliceState, N);
    UnstackScopeDictionary(AliceState);
}

static Void AnalyseFunction(SemanticAnalyserState* AliceState, FunctionImplDeclaration* N)
{
    BodyDeclaration* Body = N -> Body;
    AliceVector* Args = N -> Head -> Arguments -> Members;
    AliceVector* Flags = N -> Head -> Flags;
    AliceString* Name = N -> Head -> Name;
    AliceType* Type = N -> Head -> ReturnType;

    StackScopeDictionary(AliceState);
    StackReturnType(AliceState, Type);

    for (Usize Interator = 0; Interator < Args -> VSize; Interator++)
    {
        MemberDeclaration* Member = ((MemberDeclaration*)GetAlVector(Args, Interator));
        AnalyseMember(AliceState, Member);
    }

    AnalyseStatements(AliceState, Body);
    UnstackReturnType(AliceState);
    UnstackScopeDictionary(AliceState);
}

static Void AnalyseReturn(SemanticAnalyserState* AliceState, ReturnDeclaration* N)
{
    AliceType* ExpectedType = (*(AliceType**)LookAlStack(AliceState -> ReturnStack));
    if (N -> Value == NULL)
    {
        if (ExpectedType != NULL) RaiseErrorSemanticAnalyserState(AliceState);
        return;
    }
    AliceType* ExprType = AnalyseExpression(AliceState, N -> Value);
    N -> Value -> ResolvedType = ExprType;
    if (!(CompareAliceType(ExprType, ExpectedType)))
    {
        RaiseErrorSemanticAnalyserState(AliceState);
        return;
    }
    return;
}

static AliceType* AnalyseExpression(SemanticAnalyserState* AliceState, Expression* N)
{
    switch (N -> Type)
    {
        case LITERAL:
        {
            switch (N -> Value.Literal->Type)
            {
                case ALICETK_NUMBER:
                    N -> ResolvedType = StandardIntegerType;
                    return N -> ResolvedType;
                case ALICETK_DECIMAL:
                {
                    N -> ResolvedType = StandardFloatType;
                    return N -> ResolvedType;
                }
                case ALICETK_IDENTIFIER:
                {
                    ScopeContext* Cont = LookupSemanticAnalyserState(AliceState, AlStringFrom(N -> Value.Literal -> Literal));
                    if (Cont -> Exists)
                    {
                        N -> Symbol = Cont -> Object -> Symbol;
                        N -> ResolvedType = Cont -> Object -> Type;
                        return N -> ResolvedType;
                    }
                    RaiseErrorSemanticAnalyserState(AliceState);
                    N -> ResolvedType = &GlobalNull;
                    return N -> ResolvedType;
                }
                default:
                {
                    RaiseErrorSemanticAnalyserState(AliceState);
                    return &GlobalNull;
                }
            }
        }
        case UNARY:
        {
            AliceTokenType OprType = N -> Value.Unary -> Operator -> Type;
            Bool BooleanOperand = IsBooleanOperator(OprType);
            switch (OprType)
            {
                case ALICETK_MINUS:
                    break;
                case ALICETK_PLUS:
                    break;
                case ALICETK_EXPLICITCAST:
                    break;
                case ALICETK_COWARDCAST:
                    break;
                default:
                    break;
            }
            AliceType* UnaryOpr = AnalyseExpression(AliceState, N -> Value.Unary -> Operand);
            if (BooleanOperand) UnaryOpr = &GlobalBoolean;
            N -> ResolvedType = UnaryOpr;
            return UnaryOpr;
        }
        case BINARY:
        {
            Bool BooleanOperand = IsBooleanOperator(N -> Value.Binary -> Operator -> Type);
            AliceType* LeftType = AnalyseExpression(AliceState, N -> Value.Binary -> Left);
            AliceType* RightType = AnalyseExpression(AliceState, N -> Value.Binary -> Right);
            AliceType* InferedType = LeftType;
            if (BooleanOperand) InferedType = &GlobalBoolean;
            else if (!CompareAliceType(LeftType, RightType)) RaiseErrorSemanticAnalyserState(AliceState);
            N -> ResolvedType = InferedType;
            return InferedType;
        }
        default:
            RaiseErrorSemanticAnalyserState(AliceState);
            return &GlobalNull;
    }
}

static Void AnalyseVariableAssign(SemanticAnalyserState* AliceState, VariableAssignDeclaration* N)
{
    MemberDeclaration* Member = N -> Member;
    if (N -> Value != NULL)
    { 
        AliceType* Type = AnalyseExpression(AliceState, N -> Value);
        if (N -> Member -> Symbol == NULL) NewLocalSymbol(AlStringFrom(Type -> Literal), Type);
    }
    AnalyseMember(AliceState, N -> Member);
    return;
}

static Void AnalyseMember(SemanticAnalyserState* AliceState, MemberDeclaration* N)
{
    LocalSymbol* Sym = NewLocalSymbol(N -> Name, N -> Type);
    N -> Symbol = Sym;
    StackScopeObject(AliceState, N -> Name, NewScopeObject(N -> Type, Sym));
}

static Void AnalyseNode(SemanticAnalyserState* AliceState, ParserNode* N)
{
    switch (N -> Type)
    {
        case AsBody: 
        {
            AnalyseBody(AliceState, &(N -> Declaration.FieldBody));
            break;
        }
        case AsFunctionImpl:
        {
            AnalyseFunction(AliceState, &(N -> Declaration.FieldFunctionImpl)); 
            break;
        }
        case AsReturn:
        {
            AnalyseReturn(AliceState, &(N->Declaration.FieldReturn));
            break;
        }
        case AsExpression:
        {
            AnalyseExpression(AliceState, &(N->Declaration.FieldExpression));
            break;
        }
        case AsVariableAssign:
        {
            AnalyseVariableAssign(AliceState, &(N->Declaration.FieldVariableAssign));
            break;
        }
        case AsMember:
        {
            AnalyseMember(AliceState, &(N -> Declaration.FieldMember));
            break;
        }
    }
}

Bool GetSemanticAnalysisWasSucessfull(SemanticAnalysisResultRef Result)
{
    return (Result != NULL && Result -> Ok);
}