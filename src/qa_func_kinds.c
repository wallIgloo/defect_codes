/*
 * qa_func_kinds.c
 * 여러 형태의 함수가 테스트 대상으로 인식되는지 확인
 *   UT-005 static / inline / 매크로 함수
 *   UT-006 함수 포인터 / 가변 인자
 *
 * 확인 포인트
 *   - 프로젝트 트리에 함수가 모두 보이는지 (static, static inline 포함)
 *   - 매크로 함수(QA_SQUARE)는 함수로 인식되지 않는 것이 정상. 지원 범위를 안내하는지
 *   - 지원하지 않는 형태는 TC 작성 단계에서 명확히 안내하는지
 */
#include <stdarg.h>
#include "qa_types.h"

/* ---------------- UT-005 ---------------- */

/* 매크로 함수 : (3) -> 9, (-4) -> 16, (2+1) -> 9 (괄호 처리 확인) */
#define QA_SQUARE(x)   ((x) * (x))

/* static 함수 : 파일 밖에서 호출 불가. 대상으로 선택 가능한지 확인
 *   (10) -> 15 | (-5) -> 0 */
static sint32 qa_static_add5(sint32 a)
{
    return a + 5;
}

/* static inline 함수 : 인라인 확장된 뒤에도 커버리지가 잡히는지
 *   (3, 7) -> 7 | (9, 2) -> 9 | (4, 4) -> 4 */
static inline sint32 qa_inline_max(sint32 a, sint32 b)
{
    return (a > b) ? a : b;
}

/* 위 함수들을 쓰는 공개 함수
 *   (2, 5) -> QA_SQUARE(2)=4, max(4,5)=5, +5 -> 10
 *   (4, 1) -> 16, max(16,1)=16, +5 -> 21 */
sint32 qa_func_kinds_entry(sint32 a, sint32 b)
{
    sint32 sq = QA_SQUARE(a);
    return qa_static_add5(qa_inline_max(sq, b));
}

/* ---------------- UT-006 함수 포인터 ---------------- */

typedef sint32 (*QA_BinOp_t)(sint32 a, sint32 b);

static sint32 qa_op_add(sint32 a, sint32 b) { return a + b; }
static sint32 qa_op_sub(sint32 a, sint32 b) { return a - b; }
static sint32 qa_op_mul(sint32 a, sint32 b) { return a * b; }

/* 함수 포인터 인자
 *   op = qa_op_add 등 실제 함수 주소를 입력할 수 있는지, op = NULL -> 0
 *   COVITA 가 함수 포인터 인자를 스텁/함수 선택으로 처리하는지 확인 */
sint32 qa_apply(QA_BinOp_t op, sint32 a, sint32 b)
{
    if (op == NULL_PTR)
    {
        return 0;
    }
    return op(a, b);
}

/* 함수 포인터 테이블 + 인덱스 (범위 밖 인덱스는 NULL 반환)
 *   sel 0 -> add | 1 -> sub | 2 -> mul | 3 이상 -> NULL */
static const QA_BinOp_t s_ops[3] = { qa_op_add, qa_op_sub, qa_op_mul };

QA_BinOp_t qa_select_op(uint8 sel)
{
    if (sel >= 3u)
    {
        return (QA_BinOp_t)0;
    }
    return s_ops[sel];
}

/* 위 둘을 합친 함수 : 함수 포인터 반환값을 내부에서 사용
 *   (0, 6, 3) -> 9 | (1, 6, 3) -> 3 | (2, 6, 3) -> 18 | (7, 6, 3) -> 0 */
sint32 qa_calc_by_sel(uint8 sel, sint32 a, sint32 b)
{
    return qa_apply(qa_select_op(sel), a, b);
}

/* ---------------- UT-006 가변 인자 ---------------- */

/* 가변 인자 합계 : count 개의 sint32 를 더함
 *   (3, 1, 2, 3) -> 6 | (0) -> 0 | (2, -5, 5) -> 0
 *   가변 인자 개수를 TC 마다 다르게 줄 수 있는지 / 미지원 안내가 나오는지 확인 */
sint32 qa_varargs_sum(uint8 count, ...)
{
    va_list ap;
    sint32  sum = 0;
    uint8   i;

    va_start(ap, count);
    for (i = 0u; i < count; i++)
    {
        sum += va_arg(ap, sint32);
    }
    va_end(ap);
    return sum;
}
