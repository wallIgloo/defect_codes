/*
 * qa_sig_change_v1.c  (변경 전)
 *   UT-032 소스 변경 시 TC 동기화
 *
 * 절차
 *   1) 이 파일을 src 에 qa_sig_change.c 라는 이름으로 복사해서 로드
 *   2) 아래 함수 4개에 TC 를 만들고 저장, 실행
 *   3) qa_sig_change_v2.c 내용으로 같은 파일을 덮어쓰고 다시 로드
 *   4) 함수별로 COVITA 가 어떻게 반응하는지 확인
 *        qa_sig_unchanged : 변경 없음      -> TC 그대로 유지돼야 함
 *        qa_sig_scale     : 인자 추가·타입 변경 -> 영향받는 TC 표시와 경고
 *        qa_sig_removed   : v2 에서 삭제됨 -> 고아 TC 처리 방식 확인
 *        qa_sig_added     : v2 에서 새로 생김 -> 새 함수로 인식
 *        QA_Sig_t.gain    : uint8 -> float32 로 타입 변경 -> 기존 입력값 처리 확인
 */
#include "qa_types.h"

typedef struct
{
    uint8  id;
    uint8  gain;
} QA_Sig_t;

/* (3) -> 6 */
sint32 qa_sig_unchanged(sint32 a)
{
    return a * 2;
}

/* (100, 3) -> 300 */
sint16 qa_sig_scale(sint16 in, uint8 gain)
{
    return (sint16)(in * gain);
}

/* (7) -> 8 */
sint32 qa_sig_removed(sint32 a)
{
    return a + 1;
}

/* cfg = {1, 4}, in = 10 -> 40 */
sint32 qa_sig_struct(const QA_Sig_t *cfg, sint32 in)
{
    return in * (sint32)cfg->gain;
}
