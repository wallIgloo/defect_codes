/*
 * qa_include_macro.c
 *   UT-001 소스·헤더 로드 / include 경로
 *   UT-002 전처리 매크로 반영
 *
 * UT-001 절차
 *   1) include 경로에 inc 와 inc/config 를 모두 넣고 로드 -> 정상
 *   2) inc/config 를 빼고 다시 로드 -> "qa_config.h 를 찾을 수 없음" 같은 메시지가
 *      헤더 이름과 함께 나오는지 확인
 *
 * UT-002 절차 (전처리 설정만 바꾸고 같은 TC 재실행)
 *   설정                          | qa_macro_branch(50) 기대값
 *   ------------------------------+---------------------------
 *   (아무것도 정의 안 함)          | 55   (QA_LEVEL 1: in + OFFSET)
 *   QA_LEVEL=2                    | 110  (QA_LEVEL 2: (in + OFFSET) * 2)
 *   QA_LEVEL=2, QA_FEATURE_CLAMP  | 100  (LIMIT로 제한)
 *   QA_LEVEL=3                    | 0    (#else 분기)
 *
 *   - 소스 뷰에서 비활성 분기(#if 밖 코드)가 회색 등으로 구분되는지
 *   - 비활성 분기가 커버리지 분모에 들어가지 않는지
 */
#include "qa_types.h"
#include "qa_config.h"

sint32 qa_macro_branch(sint32 in)
{
    sint32 out;

#if (QA_LEVEL == 1)
    out = in + QA_CFG_OFFSET;
#elif (QA_LEVEL == 2)
    out = (in + QA_CFG_OFFSET) * 2;
#else
    out = 0;
    (void)in;
#endif

#ifdef QA_FEATURE_CLAMP
    if (out > QA_CFG_LIMIT)
    {
        out = QA_CFG_LIMIT;
    }
#endif

    return out;
}
