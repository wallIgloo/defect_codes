/*
 * qa_compile_error.c
 * 컴파일 오류를 일부러 일으키는 파일
 *   UT-017 컴파일 에러 표시 / ERR-001 오류 메시지 내용 / UT-002 매크로 반영
 *
 * 사용법
 *   매크로 QA_COMPILE_ERROR 값을 프로젝트 전처리 설정에 넣어서 하나씩 바꿔가며 빌드.
 *   정의하지 않거나 0이면 정상 빌드됨.
 *
 *   값 | 오류 종류                         | 확인할 것
 *   ---+-----------------------------------+-----------------------------------------
 *   1  | 세미콜론 누락 (문법 오류)          | 오류 줄 번호가 정확한지 (다음 줄로 표시되는 경우 많음)
 *   2  | 선언되지 않은 변수                 | 변수 이름이 메시지에 나오는지
 *   3  | 구조체를 정수에 대입 (타입 불일치) | 타입 이름이 메시지에 나오는지
 *   4  | 함수 인자 개수 불일치              | 함수 이름과 위치가 나오는지
 *   5  | #error 지시문                      | 사용자 메시지 문구가 그대로 보이는지
 *   6  | 존재하지 않는 헤더 include         | 헤더 이름이 메시지에 나오는지
 *   7  | 오류 여러 개 동시 발생             | 전부 나열되는지, 첫 오류만 나오는지
 *   9  | 경고만 발생 (오류 아님)            | 경고가 빌드 실패로 처리되지 않는지
 */
#include "qa_types.h"

#ifndef QA_COMPILE_ERROR
#define QA_COMPILE_ERROR 0
#endif

static sint32 qa_ce_helper(sint32 a, sint32 b)
{
    return a + b;
}

sint32 qa_compile_error_target(sint32 in)
{
    sint32 out = in;

#if (QA_COMPILE_ERROR == 1)
    out = in + 1          /* <- 세미콜론 없음 */
    out = out * 2;
#endif

#if (QA_COMPILE_ERROR == 2)
    out = in + qa_not_declared_var;
#endif

#if (QA_COMPILE_ERROR == 3)
    {
        QA_Point_t pt = { 1, 2 };
        out = pt;         /* 구조체 -> 정수 대입 */
    }
#endif

#if (QA_COMPILE_ERROR == 4)
    out = qa_ce_helper(in);   /* 인자 2개 필요 */
#endif

#if (QA_COMPILE_ERROR == 5)
#error "QA: intentional #error - COVITA should show this message as-is"
#endif

#if (QA_COMPILE_ERROR == 6)
#include "qa_header_that_does_not_exist.h"
#endif

#if (QA_COMPILE_ERROR == 7)
    out = in + undeclared_a;
    out = qa_ce_helper(in, 1, 2);
    out = in +* ;
#endif

#if (QA_COMPILE_ERROR == 9)
    {
        sint32 unused_local;          /* 미사용 변수 경고 */
        uint8  narrow = 300;          /* 범위 초과 상수 대입 경고 */
        out = out + (sint32)narrow;
    }
#endif

    return qa_ce_helper(out, 0);
}
