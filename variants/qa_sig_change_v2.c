/*
 * qa_sig_change_v2.c  (변경 후)
 *   UT-032 소스 변경 시 TC 동기화 — v1 과의 차이
 *     qa_sig_unchanged : 변경 없음
 *     qa_sig_scale     : 반환·입력 타입 sint16 -> sint32, 인자 shift 추가
 *     qa_sig_removed   : 삭제
 *     qa_sig_added     : 신규
 *     QA_Sig_t.gain    : uint8 -> float32
 */
#include "qa_types.h"

typedef struct
{
    uint8   id;
    float32 gain;
} QA_Sig_t;

/* (3) -> 6 */
sint32 qa_sig_unchanged(sint32 a)
{
    return a * 2;
}

/* (100, 3, 1) -> 150 */
sint32 qa_sig_scale(sint32 in, uint8 gain, uint8 shift)
{
    return (in * (sint32)gain) >> shift;
}

/* (5) -> -5 */
sint32 qa_sig_added(sint32 a)
{
    return -a;
}

/* cfg = {1, 1.5}, in = 10 -> 15 */
sint32 qa_sig_struct(const QA_Sig_t *cfg, sint32 in)
{
    return (sint32)((float32)in * cfg->gain);
}
