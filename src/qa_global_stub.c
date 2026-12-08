/*
 * qa_global_stub.c
 * 전역변수 입력·출력과 스텁 확인
 *   UT-014 전역변수 입력·출력
 *   UT-015 스텁 자동 생성 / 반환값 (호출 순서별)
 *   UT-016 스텁 호출 횟수·인자 검증
 *
 * ext_is_ready / ext_read_sensor / ext_write_actuator 는 qa_types.h 에 선언만 있고
 * 어디에도 정의가 없음 -> 스텁 없이 빌드하면 링크 오류(undefined reference)가 나야 정상.
 *   1) 스텁 없이 빌드해서 링크 오류 메시지가 함수 이름과 함께 나오는지 확인 (ERR-001)
 *   2) 스텁 자동 생성 후 아래 TC 수행
 */
#include "qa_types.h"

#define QA_ACT_LIMIT   (1000u)

/* 전역변수 (입력·출력 모두로 사용) */
uint8  g_qa_mode      = 1u;     /* 입력: 0 이면 출력 금지 */
uint16 g_qa_call_cnt  = 0u;     /* 출력: 정상 출력 횟수 누적 */
uint16 g_qa_err_cnt   = 0u;     /* 출력: 준비 안 됨 횟수 누적 */
uint16 g_qa_last_out  = 0u;     /* 출력: 마지막으로 내보낸 값 */

/*
 * 제어 한 주기
 *
 * TC | 전역 입력          | 스텁 설정                                 | 반환 | 기대 전역 출력                  | 기대 스텁 호출
 * ---+--------------------+-------------------------------------------+------+---------------------------------+------------------------------
 *  1 | -                  | ext_is_ready = FALSE                      | 1    | g_qa_err_cnt +1                 | read 0회, write 0회
 *  2 | mode=1, call_cnt=0 | ready=TRUE, read 1회째 400, 2회째 600     | 0    | last_out=500, call_cnt=1        | read 2회(ch=입력값), write 1회(500)
 *  3 | mode=1             | ready=TRUE, read 2000, 2000               | 0    | last_out=1000                   | write 1회(1000)
 *  4 | mode=0             | ready=TRUE, read 100, 100                 | 2    | last_out, call_cnt 변화 없음     | read 2회, write 0회
 *  5 | mode=1             | ready=TRUE, read 65535, 65535             | 0    | last_out=1000                   | (uint32 로 평균 -> 오버플로우 없음)
 *
 *  - TC2 처럼 같은 스텁이 호출 순서마다 다른 값을 돌려주게 설정할 수 있는지
 *  - 전역변수 초기값(call_cnt 등)을 TC 마다 지정할 수 있는지, 지정 안 하면 무엇이 들어가는지
 */
uint8 qa_control_step(uint8 ch)
{
    uint16 s1;
    uint16 s2;
    uint32 avg;
    uint16 out;

    if (ext_is_ready() == FALSE)
    {
        g_qa_err_cnt++;
        return 1u;
    }

    s1  = ext_read_sensor(ch);
    s2  = ext_read_sensor(ch);
    avg = ((uint32)s1 + (uint32)s2) / 2u;

    if (g_qa_mode == 0u)
    {
        return 2u;
    }

    out = (avg > QA_ACT_LIMIT) ? (uint16)QA_ACT_LIMIT : (uint16)avg;
    ext_write_actuator(out);

    g_qa_last_out = out;
    g_qa_call_cnt++;
    return 0u;
}

/*
 * 파일 static 변수로 상태를 유지하는 상태 머신
 *   상태: 0 IDLE -> (event 1) -> 1 RUN -> (event 2) -> 2 STOP -> (event 0) -> 0 IDLE
 *   잘못된 이벤트는 상태 유지
 *
 *   s_qa_state 초기값 | event | 반환(새 상태)
 *   ------------------+-------+--------------
 *   0                 | 1     | 1
 *   1                 | 2     | 2
 *   2                 | 0     | 0
 *   0                 | 2     | 0  (잘못된 이벤트)
 *   7 (정의 밖)       | 1     | 0  (복구)
 *
 *  - 파일 static 변수(s_qa_state)의 초기값을 TC 에서 지정할 수 있는지
 *  - 여러 TC 를 연속 실행할 때 이전 TC 의 상태가 다음 TC 로 넘어가는지/초기화되는지 (도구 정책 확인)
 */
static uint8 s_qa_state = 0u;

uint8 qa_state_machine(uint8 event)
{
    switch (s_qa_state)
    {
        case 0u:
            if (event == 1u) { s_qa_state = 1u; }
            break;
        case 1u:
            if (event == 2u) { s_qa_state = 2u; }
            break;
        case 2u:
            if (event == 0u) { s_qa_state = 0u; }
            break;
        default:
            s_qa_state = 0u;
            break;
    }
    return s_qa_state;
}
