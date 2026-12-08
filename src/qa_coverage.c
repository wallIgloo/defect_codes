/*
 * qa_coverage.c
 * 커버리지 계산·표시 확인
 *   UT-025 커버리지 수치 정확성   UT-026 특수 구문 처리
 *   UT-028 누적 커버리지 갱신     UI-016 커버리지 하이라이트
 *
 * 각 함수 주석의 "TC 하나만 실행했을 때" 결과가 도구 수치와 맞는지 먼저 보고,
 * TC 를 하나씩 추가하며 누적 수치가 올라가는지 확인 (UT-028).
 * ※ 도구마다 구문/분기를 세는 기준이 조금씩 다를 수 있음. 차이가 나면 도구 매뉴얼의 정의와 비교.
 */
#include "qa_types.h"

/*
 * 1) 단축 평가 (&&, ||) 와 MC/DC
 *    조건 3개(a, b, c), 판정 1개
 *
 *    MC/DC 최소 TC 세트 (4개)
 *      TC | a b c | 결과 | 비고
 *      ---+-------+------+-----------------------
 *       1 | 1 1 0 |  1   |
 *       2 | 0 1 0 |  0   | TC1과 a만 다름 -> a 독립 영향
 *       3 | 1 0 0 |  0   | TC1과 b만 다름 -> b 독립 영향
 *       4 | 1 0 1 |  1   | TC3과 c만 다름 -> c 독립 영향
 *
 *    - TC1, TC2 만 실행 -> 판정(분기) 100%, MC/DC 는 a 만 충족
 *    - TC2 처럼 a=0 이면 b 는 평가되지 않음(단축 평가).
 *      도구가 b 를 "거짓"이 아니라 "평가 안 됨"으로 처리하는지 확인
 */
uint8 qa_cov_short_circuit(boolean a, boolean b, boolean c)
{
    uint8 r;

    if ((a && b) || c)
    {
        r = 1u;
    }
    else
    {
        r = 0u;
    }
    return r;
}

/*
 * 2) 삼항 연산자
 *    TC 하나 (x = 5) 만 실행 -> 구문 100% 지만 분기는 50% 여야 함.
 *    구문 100% 로 끝나고 분기를 안 세면 결함.
 *    x = -5 추가 -> 분기 100%
 */
sint32 qa_cov_ternary(sint32 x)
{
    return (x > 0) ? x : -x;
}

/*
 * 3) 비어 있는 else
 *    TC 하나 (x = 20) 만 실행 -> 구문 100%, 분기 50% (거짓 분기 미실행)
 *    x = 3 추가 -> 분기 100%
 *    소스 뷰에서 if 줄이 "부분 커버"로 표시되는지 확인
 */
sint32 qa_cov_empty_else(sint32 x)
{
    if (x > 10)
    {
        x = 10;
    }
    return x;
}

/*
 * 4) switch : 묶인 case, fall-through, default
 *    k = 0 -> 10 | 1 -> 20 | 2 -> 20 | 3 -> 31 (case 4 로 넘어감) | 4 -> 1 | 9 -> -1
 *    - case 1 / case 2 가 각각 별도 분기로 집계되는지
 *    - k = 3 만 실행했을 때 case 4 의 r += 1 줄도 실행된 것으로 표시되는지
 *    - default 를 안 태우면 분기가 100% 가 되지 않는지
 */
sint32 qa_cov_switch(uint8 k)
{
    sint32 r = 0;

    switch (k)
    {
        case 0u:
            r = 10;
            break;
        case 1u:
        case 2u:
            r = 20;
            break;
        case 3u:
            r = 30;
            /* fall through */
        case 4u:
            r += 1;
            break;
        default:
            r = -1;
            break;
    }
    return r;
}

/*
 * 5) 반복문 : 0회 / 1회 / 여러 번
 *    n = 0 -> 0 (루프 진입 안 함) | n = 1 -> 1 | n = 5 -> 15
 *    n = 0 만 실행하면 루프 본문이 미커버로 표시되는지
 */
uint32 qa_cov_loop(uint8 n)
{
    uint32 sum = 0u;
    uint8  i;

    for (i = 1u; i <= n; i++)
    {
        sum += i;
        if (i == 255u)
        {
            break;          /* n = 255 일 때 i++ 랩어라운드로 무한루프 방지 */
        }
    }
    return sum;
}

/*
 * 6) 도달 불가능 코드
 *    uint8 은 255 를 넘을 수 없어서 x > 300 은 항상 거짓 -> 해당 줄은 어떤 TC 로도 커버 불가.
 *    - 도구가 이를 "도달 불가"로 따로 표시하거나 제외(justify) 기능을 제공하는지
 *    - 자동 생성(UT-029)이 이 분기를 채우려고 끝없이 시도하지 않는지
 *    x = 5 -> 5 | x = 255 -> 255
 */
uint16 qa_cov_unreachable(uint8 x)
{
    uint16 r = x;

    if ((uint16)x > 300u)
    {
        r = 0xFFFFu;        /* 도달 불가 */
    }
    return r;
}

/*
 * 7) 조건 4개 MC/DC
 *    (a || b) && (c || !d)
 *    MC/DC 최소 TC 세트 (5개 = 조건 수 + 1)
 *      TC | a b c d | 결과 | 비고
 *      ---+---------+------+-------------------------
 *       1 | 1 0 1 1 |  1   |
 *       2 | 0 0 1 1 |  0   | TC1과 a만 다름 -> a 독립 영향
 *       3 | 0 1 1 1 |  1   | TC2와 b만 다름 -> b 독립 영향
 *       4 | 1 0 0 1 |  0   | TC1과 c만 다름 -> c 독립 영향
 *       5 | 1 0 0 0 |  1   | TC4와 d만 다름 -> d 독립 영향
 *    - TC1 만 실행하면 MC/DC 충족 조건 0개, TC2~TC5 를 차례로 추가할 때마다 1, 2, 3, 4개로 늘어나는지 확인
 *    - TC2 에서는 (a || b) 가 거짓이라 c, d 가 평가되지 않음 (단축 평가)
 */
uint8 qa_cov_mcdc4(boolean a, boolean b, boolean c, boolean d)
{
    if ((a || b) && (c || !d))
    {
        return 1u;
    }
    return 0u;
}
