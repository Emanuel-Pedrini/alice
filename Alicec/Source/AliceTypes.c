#include "Headers/AliceTypes.h"
#include "External/Libraries.h"

#define DeclareConstantType(Type, NType, Signed, BitWidth) AliceType Global##Type = {\
.Literal = #Type,\
.Kind = AlType_##Type,\
.Information.Numeric = {\
NType,\
Signed,\
BitWidth\
}};

DeclareConstantType(i8, AlNumericType_Integer, True, 8)
DeclareConstantType(i16, AlNumericType_Integer, True, 16)
DeclareConstantType(i32, AlNumericType_Integer, True, 32)
DeclareConstantType(i64, AlNumericType_Integer, True, 64)
DeclareConstantType(u8, AlNumericType_Integer, False, 8)
DeclareConstantType(u16, AlNumericType_Integer, False, 16)
DeclareConstantType(u32, AlNumericType_Integer, False, 32)
DeclareConstantType(u64, AlNumericType_Integer, False, 64)
DeclareConstantType(i128, AlNumericType_Integer, True, 128)
DeclareConstantType(u128, AlNumericType_Integer, False, 128)
DeclareConstantType(f32, AlNumericType_Floating, True, 32)
DeclareConstantType(f64, AlNumericType_Floating, True, 64)
DeclareConstantType(Boolean, AlNumericType_Integer, False, 1)
DeclareConstantType(Char, AlNumericType_Integer, False, 8)
DeclareConstantType(Null, AlNumericType_Integer, False, 8)
DeclareConstantType(Pointer, AlNumericType_Integer, False, 8)

Bool IsBooleanOperator(AliceTokenType Type)
{
    switch (Type)
    {
        case ALICETK_LEFTARROW:
        case ALICETK_RIGHTARROW:
        case ALICETK_GREATEREQUAL:
        case ALICETK_LESSEQUAL:
        case ALICETK_EQUALEQUAL:
        case ALICETK_NOTEQUAL:
        case ALICETK_AND:
        case ALICETK_OR:
        case ALICETK_NOT:
            return True;
        default:
            return False;
    }
}

AliceType* NewAliceType(CString Literal, AliceTypeKind Kind, AliceType* InternType)
{
    AliceType* AlType = AlAllocate(sizeof(AliceType));
    AlType -> Kind = Kind;
    AlType -> Literal = Literal;
    if (Kind == AlType_Generic)
    {
        AlType -> Information.Generic.ElementType = InternType;
        AlType -> Information.Generic.SizeExpressed = False;
        AlType -> Information.Generic.SizeExpression = NULL;
    }
    return AlType;
}

AliceString* ConversionToString__AliceType(AliceType* AlType)
{
    if (AlType == NULL) return AlStringFrom("Null");
    else if (AlType -> Kind == AlType_Pointer) 
    {
        AliceString* Result = AlStringFrom("Ptr<( ");
        AppendAlString(Result, ConversionToString__AliceType(AlType -> Information.Pointer.ElementType) -> Chars);
        AppendAlString(Result, " )>");
        return Result;
    }
    else {
        return AlStringFrom(AlType -> Literal);
    }
}

Bool CompareAliceType(AliceType* Type, AliceType* OtherType)
{
    if (Type == OtherType) return True;
    else if (Type -> Kind != OtherType -> Kind) return False;
    else if (Type -> Kind == AlType_Userdata) return (strcmp(Type -> Literal, OtherType -> Literal) == 0);
    else if (Type -> Kind == AlType_Generic) return CompareAliceType(
        Type -> Information.Generic.ElementType, 
        OtherType -> Information.Generic.ElementType
    );
    return True;
}

AliceDictionary* GlobaStringToAlTypelDictionary = NULL;
#define StringKind(K) AliceTypeKind PointerTo##K = AlType_##K;NewElementAlDictionary(GlobaStringToAlTypelDictionary, AlStringFrom(#K), &Global##K);
AliceType*NativeAlTypeFromString(AliceString* Key, Bool Override)
{
    if (GlobaStringToAlTypelDictionary == NULL) 
    {
        GlobaStringToAlTypelDictionary = NewAlDictionary(sizeof(AliceType*));
        StringKind(u8)
        StringKind(u16)
        StringKind(u32)
        StringKind(u64)
        StringKind(i8)
        StringKind(i16)
        StringKind(i32)
        StringKind(i64)
        StringKind(f32)
        StringKind(f64)
        StringKind(Null)
    }
    if (AlDictionaryContains(GlobaStringToAlTypelDictionary, Key) && !Override)
        return (*(AliceType**)GetAlDictionary(GlobaStringToAlTypelDictionary, Key));
    return NULL;
}

AliceCastingType CastingType(AliceType* FromType, AliceType* ToType)
{
    if (FromType == ToType) return AlCastingType_NoCasting;
    if (NumericType(FromType -> Kind) && NumericType(ToType -> Kind))
    {
        AliceTypeNumericInformation FromNumericInfo = FromType -> Information.Numeric;
        AliceTypeNumericInformation ToNumericInfo = ToType -> Information.Numeric;

        Bool SameSigning = FromNumericInfo.IsSigned == ToNumericInfo.IsSigned;
        Bool FloatToInteger = FromNumericInfo.Type > ToNumericInfo.Type;
        Bool ToABiggerSize = ToNumericInfo.BitWidth >= FromNumericInfo.BitWidth;
        if (!SameSigning) return AlCastingType_Explicit;
        else if (!ToABiggerSize) return AlCastingType_Explicit;
        else if (FloatToInteger) return AlCastingType_Explicit;
        else return AlCastingType_Implicit;
    }
    else
    {
        return AlCastingType_Invalid;
    }
}