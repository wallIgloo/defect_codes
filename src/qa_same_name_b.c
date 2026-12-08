/*
 * qa_same_name_b.c
 *   UT-007 동일 이름 static 함수 구분 (qa_same_name_a.c 와 짝)
 *   이 파일의 qa_calc(10) -> 13
 */
#include "qa_types.h"

static sint32 qa_calc(sint32 x)
{
    return x + 3;
}

/* (10) -> 13 */
sint32 qa_same_name_entry_b(sint32 x)
{
    return qa_calc(x);
}
