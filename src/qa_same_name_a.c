/*
 * qa_same_name_a.c
 *   UT-007 동일 이름 static 함수 구분
 *   qa_same_name_b.c 에도 같은 이름의 static 함수 qa_calc() 가 있음.
 *
 *   이 파일의 qa_calc(10) -> 20 (x2)
 *   b 파일의  qa_calc(10) -> 13 (+3)
 *
 *   - 프로젝트 트리에서 두 함수가 파일별로 구분되는지
 *   - 각각에 TC 를 만들었을 때 TC·결과·커버리지가 섞이지 않는지
 *   - 리포트에 파일명이 함께 나와서 구분되는지
 */
#include "qa_types.h"

static sint32 qa_calc(sint32 x)
{
    return x * 2;
}

/* (10) -> 20 */
sint32 qa_same_name_entry_a(sint32 x)
{
    return qa_calc(x);
}
