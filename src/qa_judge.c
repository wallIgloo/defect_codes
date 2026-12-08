/*
 * qa_judge.c
 * 판정(기대값 비교) 기능 확인
 *   UT-021 Pass/Fail 판정
 *   UT-022 실수 비교 허용오차
 *   UT-023 기대값 미입력 처리
 */
#include "qa_types.h"

/*
 * UT-021 : 일부러 틀린 기대값을 넣어 Fail 표시 확인
 *   TC1: in = 5, 기대 6 -> Pass
 *   TC2: in = 5, 기대 7 -> Fail (실제 6 / 기대 7 이 함께 표시되는지)
 *   TC3: in = 2147483647, 기대 -2147483648 -> 오버플로우 [환경 의존], 결과 표시 확인
 */
sint32 qa_judge_plus_one(sint32 in)
{
    return in + 1;
}

/*
 * UT-022 : 실수 오차
 *   (0.1, 0.2) -> 0.30000000000000004
 *     기대 0.3, 허용오차 0     -> Fail 이 정상
 *     기대 0.3, 허용오차 1e-9  -> Pass
 */
float64 qa_double_add(float64 a, float64 b)
{
    return a + b;
}

/*
 * UT-022 : float 누적 오차
 *   step = 0.1, n = 10 -> 1.0000001 (float32)
 *     기대 1.0, 허용오차 0     -> Fail
 *     기대 1.0, 허용오차 1e-6  -> Pass
 *   표시 자릿수가 부족해서 화면에는 1.0 으로 보이는데 Fail 이 나는지도 확인
 */
float32 qa_float_accumulate(float32 step, uint8 n)
{
    float32 sum = 0.0f;
    uint8   i;

    for (i = 0u; i < n; i++)
    {
        sum += step;
    }
    return sum;
}

/*
 * UT-023 : 출력이 여러 개일 때 일부만 기대값을 넣는 경우
 *   반환값 없음(void). 출력은 전역변수 2개.
 *   in = 4 -> g_qa_judge_out = 8, g_qa_judge_flag = 1
 *   in = -1 -> g_qa_judge_out = -2, g_qa_judge_flag = 0
 *
 *   TC-A: out 기대값만 입력, flag 기대값 비움 -> 비운 항목을 Pass 로 처리하지 않는지
 *   TC-B: 두 기대값 모두 비움 -> TC 전체가 "미판정" 등으로 표시되는지
 *   TC-C: 반환값이 없는 함수에서 반환값 칸이 비활성인지
 */
sint32 g_qa_judge_out  = 0;
uint8  g_qa_judge_flag = 0u;

void qa_judge_global_out(sint32 in)
{
    g_qa_judge_out  = in * 2;
    g_qa_judge_flag = (in > 0) ? 1u : 0u;
}

/*
 * UT-023 : 포인터 출력 2개 + 반환값
 *   (3) -> 반환 TRUE, *o1 = 6, *o2 = 9
 *   o2 = NULL -> 반환 FALSE, *o1 은 바뀌지 않음
 */
boolean qa_judge_multi_out(sint32 in, sint32 *o1, sint32 *o2)
{
    if ((o1 == NULL_PTR) || (o2 == NULL_PTR))
    {
        return FALSE;
    }
    *o1 = in * 2;
    *o2 = in * 3;
    return TRUE;
}

/*
 * 구조체 반환값 비교
 *   (10, 20) -> { 20, 21 }
 *   멤버별 기대값 입력·비교가 되는지
 */
QA_Point_t qa_judge_struct_ret(sint16 x, sint16 y)
{
    QA_Point_t p;

    p.x = (sint16)(x * 2);
    p.y = (sint16)(y + 1);
    return p;
}
