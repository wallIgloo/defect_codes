/*
 * qa_types_input.c
 * 자료형 경계값 / 특수값 / 복합 자료형 입력 확인
 *   UT-008 정수형 경계값      UT-009 실수형 특수값
 *   UT-010 포인터 / 배열      UT-011 구조체 / union / enum / bitfield
 *   UT-012 입력 형식 검증     UT-024 오버플로우 결과 표시
 *
 * 기대값은 x86-64 / gcc 호스트 실행 기준. 타겟 컴파일러에서는 다를 수 있는 항목에 [환경 의존] 표시.
 */
#include <float.h>
#include "qa_types.h"

/* ================================================================== */
/* UT-008 / UT-024 정수 경계값과 오버플로우                            */
/* ================================================================== */

/*
 * uint8 덧셈 랩어라운드
 *   (0, 0) -> 0 | (255, 0) -> 255 | (200, 100) -> 44 | (255, 255) -> 254
 */
uint8 qa_u8_add(uint8 a, uint8 b)
{
    return (uint8)(a + b);
}

/*
 * sint16 부호 반전
 *   (100) -> -100 | (32767) -> -32767 | (-32768) -> -32768  [환경 의존: 결과가 표현 범위 밖]
 */
sint16 qa_s16_negate(sint16 a)
{
    return (sint16)(-a);
}

/*
 * uint32 곱셈 오버플로우
 *   (65535, 65537) -> 4294967295 | (65536, 65536) -> 0 | (4294967295, 2) -> 4294967294
 */
uint32 qa_u32_mul(uint32 a, uint32 b)
{
    return a * b;
}

/*
 * uint8 입력에 배수를 곱해 uint8 에 저장 (min/max 미정의 변수의 오버플로우 패턴)
 *   sel 0: x4  -> in >= 64 부터 오버플로우   (64 -> 0,   63 -> 252)
 *   sel 1: x8  -> in >= 32 부터               (32 -> 0,   31 -> 248)
 *   sel 2: x16 -> in >= 16 부터               (16 -> 0,   15 -> 240)
 *   sel 3: x64 -> in >= 4  부터               (4  -> 0,   3  -> 192)
 *   sel 그 외 -> in 그대로
 */
uint8 qa_u8_scale(uint8 in, uint8 sel)
{
    uint8 out;

    switch (sel)
    {
        case 0u:  out = (uint8)(in * 4u);  break;
        case 1u:  out = (uint8)(in * 8u);  break;
        case 2u:  out = (uint8)(in * 16u); break;
        case 3u:  out = (uint8)(in * 64u); break;
        default:  out = in;                break;
    }
    return out;
}

/*
 * float32 -> uint16 형변환 (single 값이 uint16 범위를 넘는 패턴)
 *   1234.9 -> 1234 | 65535.0 -> 65535
 *   70000.0 / -1.0 / NaN -> C 표준상 정의되지 않은 동작 [환경 의존]
 *     호스트(x86 gcc -O0)에서는 70000.0 -> 4464 등이 나오지만 타겟과 다를 수 있음.
 *     도구가 이 상황을 경고하거나 결과를 그대로 보여주는지 확인.
 */
uint16 qa_float_to_u16(float32 a)
{
    return (uint16)a;
}

/* ================================================================== */
/* UT-009 실수형 특수값                                                */
/* ================================================================== */

/*
 * 실수 분류
 *   반환 0: 양수  | 1: 음수 | 2: 0 (-0.0 포함) | 3: NaN | 4: +Inf | 5: -Inf
 *   TC 예: 1.5 -> 0 | -0.001 -> 1 | -0.0 -> 2 | NaN -> 3 | Inf -> 4 | -Inf -> 5
 *          1e-45 (비정규수) -> 0 | 3.4028235e38 (FLT_MAX) -> 0
 *   NaN / Inf / -0.0 을 입력칸에 넣을 수 있는지, 어떻게 표기하는지 확인
 */
uint8 qa_float_classify(float32 x)
{
    uint8 cls;

    if (x != x)
    {
        cls = 3u;
    }
    else if (x > FLT_MAX)
    {
        cls = 4u;
    }
    else if (x < -FLT_MAX)
    {
        cls = 5u;
    }
    else if (x == 0.0f)
    {
        cls = 2u;
    }
    else if (x < 0.0f)
    {
        cls = 1u;
    }
    else
    {
        cls = 0u;
    }
    return cls;
}

/*
 * 실수 나눗셈 : 0으로 나눠도 크래시 없이 Inf / NaN 이 나옴
 *   (1.0, 4.0) -> 0.25 | (1.0, 0.0) -> +Inf | (-1.0, 0.0) -> -Inf | (0.0, 0.0) -> NaN
 *   결과칸에 Inf / NaN 이 올바르게 표시되고, 기대값 Inf 와 비교가 되는지 확인
 */
float64 qa_double_div(float64 a, float64 b)
{
    return a / b;
}

/* ================================================================== */
/* UT-010 포인터 / 배열                                                */
/* ================================================================== */

/*
 * 배열 합계
 *   arr = {1,2,3,4,5}, len = 5 -> 15
 *   arr = {255,255,255}, len = 3 -> 765
 *   arr = NULL, len = 3 -> 0xFFFF (NULL 처리 분기)
 *   len = 0 -> 0
 *   배열 일부 원소만 입력하고 나머지는 기본값(0)으로 들어가는지 확인
 */
uint16 qa_ptr_sum(const uint8 *arr, uint8 len)
{
    uint16 sum = 0u;
    uint8  i;

    if (arr == NULL_PTR)
    {
        return 0xFFFFu;
    }
    for (i = 0u; i < len; i++)
    {
        sum = (uint16)(sum + arr[i]);
    }
    return sum;
}

/*
 * 2차원 배열 입력
 *   m = {{1,0,0},{0,2,0},{0,0,3}} -> 6
 *   m = {{-32768,0,0},{0,-1,0},{0,0,0}} -> -32769 (sint32 로 계산해 오버플로우 없음)
 */
sint32 qa_matrix_trace(const sint16 m[3][3])
{
    return (sint32)m[0][0] + (sint32)m[1][1] + (sint32)m[2][2];
}

/*
 * 포인터 출력 인자 (반환값 + 포인터로 값 전달)
 *   out 유효, in = 7  -> 반환 TRUE, *out = 49
 *   out = NULL        -> 반환 FALSE
 *   출력 포인터의 실행 후 값을 기대값으로 설정·비교할 수 있는지 확인
 */
boolean qa_ptr_out(sint32 *out, sint32 in)
{
    if (out == NULL_PTR)
    {
        return FALSE;
    }
    *out = in * in;
    return TRUE;
}

/*
 * 문자열 입력 (최대 64자 검사)
 *   "abc" -> 3 | "" -> 0 | NULL -> 0xFF | 64자 이상 -> 64
 *   "가나다" (UTF-8) -> 9, (CP949) -> 6  : 한글 입력 시 인코딩 확인용
 */
uint8 qa_str_len(const char *s)
{
    uint8 n = 0u;

    if (s == NULL_PTR)
    {
        return 0xFFu;
    }
    while ((s[n] != '\0') && (n < 64u))
    {
        n++;
    }
    return n;
}

/* ================================================================== */
/* UT-011 구조체 / union / enum / bitfield                             */
/* ================================================================== */

/*
 * enum 입력
 *   QA_MODE_OFF(0) -> 0 | QA_MODE_IDLE(1) -> 1 | QA_MODE_RUN(5) -> 2 | QA_MODE_ERROR(255) -> 3
 *   정의되지 않은 값(예: 3) -> 99 (default 분기)
 *   -> 입력칸에서 enum 이름 선택이 되는지, 정의 밖 숫자 입력을 허용/거부하는지 확인
 */
uint8 qa_enum_index(QA_Mode_t m)
{
    uint8 idx;

    switch (m)
    {
        case QA_MODE_OFF:   idx = 0u; break;
        case QA_MODE_IDLE:  idx = 1u; break;
        case QA_MODE_RUN:   idx = 2u; break;
        case QA_MODE_ERROR: idx = 3u; break;
        default:            idx = 99u; break;
    }
    return idx;
}

/*
 * bitfield 범위 초과 대입 (level 은 3비트: 0~7)
 *   level = 5 -> 반환 5
 *   level = 9 -> 반환 1 (상위 비트 잘림)
 *   -> 입력칸에서 bitfield 에 8 이상을 넣을 때 경고가 나오는지도 확인
 */
uint8 qa_bitfield_set(QA_Flags_t *f, uint8 level)
{
    if (f == NULL_PTR)
    {
        return 0xFFu;
    }
    f->level = level;
    return (uint8)f->level;
}

/*
 * union : 같은 메모리를 다른 타입으로 보기
 *   pkt.raw = 0x12345678 -> 반환 0x78 (리틀 엔디언) [환경 의존: 빅 엔디언이면 0x12]
 *   -> union 멤버 중 어느 것으로 입력할지 선택 가능한지,
 *      raw 입력 후 bytes/word 값이 함께 표시되는지 확인
 */
uint8 qa_union_first_byte(QA_Packet_t pkt)
{
    return pkt.bytes[0];
}

/*
 * 중첩 구조체 종합
 *   cfg = NULL                          -> -1
 *   mode = OFF                          -> 0
 *   mode = IDLE, flags.level = 6        -> 6
 *   mode = RUN, flags.enable = 0        -> -4
 *   mode = RUN, flags.enable = 1,
 *     pts = {(1,2),(3,4),(5,6)},
 *     pkt.word.lo = 100, gain = 2.0     -> (1+3+5) + 100 = 109, *2.0 -> 218
 *   mode = ERROR                        -> -2
 *   mode = 3 (정의 밖)                  -> -3
 */
sint32 qa_config_eval(const QA_Config_t *cfg)
{
    sint32 val;
    uint8  i;

    if (cfg == NULL_PTR)
    {
        return -1;
    }

    switch (cfg->mode)
    {
        case QA_MODE_OFF:
            val = 0;
            break;
        case QA_MODE_IDLE:
            val = (sint32)cfg->flags.level;
            break;
        case QA_MODE_RUN:
            if (cfg->flags.enable == 0u)
            {
                val = -4;
            }
            else
            {
                val = 0;
                for (i = 0u; i < 3u; i++)
                {
                    val += cfg->pts[i].x;
                }
                val += (sint32)cfg->pkt.word.lo;
                val = (sint32)((float32)val * cfg->gain);
            }
            break;
        case QA_MODE_ERROR:
            val = -2;
            break;
        default:
            val = -3;
            break;
    }
    return val;
}
