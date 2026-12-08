/*
 * qa_runtime_error.c
 * 실행 중 오류를 일부러 일으키는 함수 모음
 *   UT-018 무한루프 타임아웃 / UT-019 실행 중 크래시 / UT-020 일괄 실행·중단
 *   ERR-001~003 오류 메시지·로그 / ERR-014 실행 취소 후 상태
 *
 * 공통 확인 포인트
 *   - 오류 TC만 실패 처리되고 COVITA 자체는 종료되지 않는가
 *   - 실패 원인(타임아웃 / 크래시 종류)이 결과에 표시되는가
 *   - 오류 TC 바로 다음 TC가 정상 실행되는가 (정상 TC를 앞뒤로 배치)
 */
#include <stdlib.h>
#include "qa_types.h"

/* ------------------------------------------------------------------ */
/* UT-018 무한루프                                                     */
/* ------------------------------------------------------------------ */

/*
 * mode == 1 이면 빠져나오지 못하는 무한루프.
 *   TC1: mode = 0 -> 반환 0 (정상)
 *   TC2: mode = 1 -> 타임아웃 처리돼야 함
 *   TC3: mode = 0 -> TC2 이후에도 정상 실행되는지 확인
 */
uint8 qa_infinite_loop(uint8 mode)
{
    volatile uint32 cnt = 0u;   /* 최적화로 루프가 사라지지 않도록 volatile */

    if (mode == 1u)
    {
        while (1)
        {
            cnt++;
        }
    }
    return (uint8)cnt;
}

/*
 * 실무에서 자주 나오는 무한루프 결함: uint8 카운터 < uint16 목표값
 *   TC1: target = 10  -> 반환 10
 *   TC2: target = 255 -> 반환 255
 *   TC3: target = 256 -> i가 255에서 0으로 돌아가 무한루프 (타임아웃)
 */
uint16 qa_loop_counter_overflow(uint16 target)
{
    uint8  i;
    uint16 sum = 0u;

    for (i = 0u; i < target; i++)
    {
        sum++;
    }
    return sum;
}

/*
 * 오래 걸리지만 끝나는 루프. 타임아웃 설정값 경계 확인용.
 *   n = 1000        -> 즉시 종료, 반환 1000
 *   n = 4000000000  -> 수 초 소요 (타임아웃 설정보다 짧은지/긴지에 따라 결과 비교)
 */
uint32 qa_long_running(uint32 n)
{
    volatile uint32 i;
    uint32 acc = 0u;

    for (i = 0u; i < n; i++)
    {
        acc++;
    }
    return acc;
}

/* ------------------------------------------------------------------ */
/* UT-019 크래시                                                       */
/* ------------------------------------------------------------------ */

/*
 * NULL 체크 없는 포인터 역참조
 *   TC1: p -> 값 7  : 반환 7
 *   TC2: p = NULL   : 접근 위반(Segmentation fault / Access violation)
 */
sint32 qa_null_deref(const sint32 *p)
{
    return *p;
}

/*
 * 0으로 나누기 (정수)
 *   TC1: a = 10, b = 2 -> 반환 5
 *   TC2: a = 10, b = 0 -> 정수 0 나누기 예외 (x86: SIGFPE / Divide by zero)
 *   ※ 타겟 MCU에 따라 예외 없이 0이 나오기도 함 -> 호스트/타겟 결과 차이도 확인
 */
sint32 qa_div_zero(sint32 a, sint32 b)
{
    return a / b;
}

/*
 * 0이 아닌데도 죽는 나눗셈: INT_MIN / -1
 *   TC1: a = -2147483648, b = 2  -> 반환 -1073741824
 *   TC2: a = -2147483648, b = -1 -> x86에서 SIGFPE (결과가 표현 범위 밖)
 */
sint32 qa_div_min_by_minus_one(sint32 a, sint32 b)
{
    if (b == 0)
    {
        return 0;
    }
    return a / b;
}

/*
 * 재귀 깊이에 따른 스택 오버플로우
 *   TC1: depth = 10       -> 반환 10
 *   TC2: depth = 10000000 -> 스택 오버플로우
 */
uint32 qa_stack_overflow(uint32 depth)
{
    volatile uint8 buf[256];        /* 프레임 크기를 키움 */

    buf[0] = (uint8)depth;
    if (depth == 0u)
    {
        return 0u;
    }
    return 1u + qa_stack_overflow(depth - 1u) + (uint32)(buf[0] - (uint8)depth);
}

/*
 * 배열 범위 밖 접근
 *   TC1: idx = 2          -> 반환 30
 *   TC2: idx = 4          -> 범위 밖 읽기. 크래시 없이 쓰레기값이 나올 수 있음
 *                            (도구가 범위 초과를 경고하는지 확인)
 *   TC3: idx = 0x10000000 -> 매우 먼 주소 접근, 크래시
 */
static const sint32 s_table[4] = { 10, 20, 30, 40 };

sint32 qa_array_oob(uint32 idx)
{
    return s_table[idx];
}

/*
 * 범위 밖 쓰기: 다른 전역변수를 덮어쓸 수 있음
 *   TC1: idx = 1, val = 9 -> g_oob_buf[1] = 9, g_oob_guard 그대로 0xA5
 *   TC2: idx = 4, val = 9 -> 메모리 배치에 따라 g_oob_guard가 바뀔 수 있음
 *                            (전역변수 출력 비교로 이상이 드러나는지 확인)
 */
uint8 g_oob_buf[4];
uint8 g_oob_guard = 0xA5u;

void qa_array_oob_write(uint8 idx, uint8 val)
{
    g_oob_buf[idx] = val;
}

/*
 * 테스트 대상이 프로세스를 직접 끝내는 경우
 *   TC1: code = 0 -> 반환 0
 *   TC2: code = 1 -> exit(3) : 실행 프로세스 종료. 도구가 결과를 어떻게 처리하는지 확인
 *   TC3: code = 2 -> abort() : 비정상 종료
 */
uint8 qa_exit_call(uint8 code)
{
    if (code == 1u)
    {
        exit(3);
    }
    else if (code == 2u)
    {
        abort();
    }
    else
    {
        /* 정상 */
    }
    return 0u;
}

/*
 * 초기화되지 않은 지역변수 반환 (flag == 0)
 *   실행할 때마다 결과가 달라질 수 있음.
 *   정적 분석 경고 또는 결과 불안정 표시가 나오는지 확인.
 */
sint32 qa_uninit_local(uint8 flag)
{
    sint32 result;

    if (flag != 0u)
    {
        result = 100;
    }
    return result;   /* flag == 0 이면 미초기화 값 */
}
