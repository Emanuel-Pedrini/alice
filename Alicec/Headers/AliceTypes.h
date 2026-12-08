#ifndef _AliceTypesH_
#define _AliceTypesH_

#include "Headers/AliceMemoryManagement.h"
#include "Headers/AliceDevelopmentTypes.h"
#include "Headers/PrattParsing.h"
#include "External/Libraries.h"
#include "Headers/Lexer.h"
#include "Headers/ForwardInclude.h"

extern AliceDictionary* GlobaStringToAlTypelDictionary;
typedef enum
{
    AlType_i8 = -1,
    AlType_i16 = -2,
    AlType_i32 = -4,
    AlType_i64 = -8,
    AlType_i128 = -16,
    AlType_u8 = 1,
    AlType_u16 = 2,
    AlType_u32 = 4,
    AlType_u64 = 8,
    AlType_u128 = 16,
    AlType_f32 = 32,
    AlType_f64 = 64,
    AlType_Char= -255,
    AlType_Boolean = -256,
    AlType_Pointer = 256,
    AlType_Generic = 512,
    AlType_Userdata = 1024,
    AlType_Null = 2048
} AliceTypeKind;
#define NumericType(T) (T <= AlType_f64)
#define ExternConstantType(T) extern AliceType Global##T;
ExternConstantType(i8)
ExternConstantType(i16)
ExternConstantType(i32)
ExternConstantType(i64)
ExternConstantType(i128)
ExternConstantType(u8)
ExternConstantType(u16)
ExternConstantType(u32)
ExternConstantType(u64)
ExternConstantType(u128)
ExternConstantType(f32)
ExternConstantType(f64)
ExternConstantType(Boolean)
ExternConstantType(Char)
ExternConstantType(Null)

struct Struct__AliceTypePointerInformation
{
    AliceType* ElementType;
};

struct Struct__AliceTypeComplexInformation
{
    AliceVector* Fields;
    AliceVector* Methods;
};

struct Struct__AliceTypeGenericInformation
{
    AliceType* ElementType;
    Bool SizeExpressed;
    Expression* SizeExpression;
};

struct Struct__AliceTypeNumericInformation
{
    AliceNumericType Type;
    Bool IsSigned;
    Usize BitWidth;
};

union Union__AliceTypeInformation
{
    AliceTypeComplexInformation Complex;
    AliceTypeGenericInformation Generic;
    AliceTypePointerInformation Pointer;
    AliceTypeNumericInformation Numeric;
};

struct Struct__AliceType
{
    CString Literal;
    AliceTypeKind Kind;
    AliceTypeInformation Information;
};

AliceType* NewAliceType(CString Literal, AliceTypeKind Kind, AliceType* InternType);
AliceString* ConversionToString__AliceType(AliceType* AlType);
AliceType*NativeAlTypeFromString(AliceString* Key, Bool Override);
Bool CompareAliceType(AliceType* Type, AliceType* OtherType);
Bool IsBooleanOperator(AliceTokenType Type);
AliceCastingType CastingType(AliceType* FromType, AliceType* ToType);
#endif