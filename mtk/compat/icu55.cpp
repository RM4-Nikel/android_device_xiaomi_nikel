// SPDX-License-Identifier: Apache-2.0
// MTK agpsd imports these stable ICU C converter APIs using ICU55 symbol names.
// Converter objects and callbacks are all created and consumed by the current
// ICU implementation. No foreign converter object is accessed or fabricated.
#include <unicode/ucnv.h>
#include <unicode/ucnv_err.h>

extern "C" {
UConverter* ucnv_open_55(const char* name, UErrorCode* error) {
    return ucnv_open(name, error);
}
void ucnv_close_55(UConverter* converter) { ucnv_close(converter); }
void ucnv_convertEx_55(UConverter* targetCnv, UConverter* sourceCnv,
                      char** target, const char* targetLimit,
                      const char** source, const char* sourceLimit,
                      UChar* pivotStart, UChar** pivotSource,
                      UChar** pivotTarget, const UChar* pivotLimit,
                      UBool reset, UBool flush, UErrorCode* error) {
    ucnv_convertEx(targetCnv, sourceCnv, target, targetLimit, source, sourceLimit,
                   pivotStart, pivotSource, pivotTarget, pivotLimit, reset, flush, error);
}
void ucnv_setFromUCallBack_55(UConverter* converter,
        UConverterFromUCallback action, const void* context,
        UConverterFromUCallback* oldAction, const void** oldContext,
        UErrorCode* error) {
    ucnv_setFromUCallBack(converter, action, context, oldAction, oldContext, error);
}
void ucnv_setToUCallBack_55(UConverter* converter,
        UConverterToUCallback action, const void* context,
        UConverterToUCallback* oldAction, const void** oldContext,
        UErrorCode* error) {
    ucnv_setToUCallBack(converter, action, context, oldAction, oldContext, error);
}
void UCNV_FROM_U_CALLBACK_STOP_55(const void* context,
        UConverterFromUnicodeArgs* args, const UChar* units, int32_t length,
        UChar32 codePoint, UConverterCallbackReason reason, UErrorCode* error) {
    UCNV_FROM_U_CALLBACK_STOP(context, args, units, length, codePoint, reason, error);
}
void UCNV_TO_U_CALLBACK_STOP_55(const void* context,
        UConverterToUnicodeArgs* args, const char* units, int32_t length,
        UConverterCallbackReason reason, UErrorCode* error) {
    UCNV_TO_U_CALLBACK_STOP(context, args, units, length, reason, error);
}
}
