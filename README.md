# COVITA UNIT 테스트 QA 예시 코드

`COVITA_UNIT_QA_체크리스트.xlsx`의 항목 ID(UT-xxx, ERR-xxx, UI-xxx)에 맞춰 만든 C 예시 코드입니다.
일부러 오류를 내거나 경계 상황을 만드는 함수들이고, 각 함수 위 주석에 **TC 입력값 → 기대 결과**를 적어 두었습니다.

- 모든 기대값은 x86-64 / gcc 호스트 실행으로 확인했습니다.
- `[환경 의존]` 표시가 있는 값은 C 표준상 정의되지 않았거나 컴파일러·타겟마다 다를 수 있는 값입니다.
  이런 항목은 값이 맞는지보다 **COVITA가 이 상황을 어떻게 표시·경고하는지**를 보는 용도입니다.

## 폴더 구성

```
covita_qa_samples/
├─ inc/
│  ├─ qa_types.h            공통 자료형, 구조체/union/enum/bitfield, 외부 함수 선언(스텁 대상)
│  └─ config/qa_config.h    include 경로 테스트용 (일부러 하위 폴더에 둠)
├─ src/                     프로젝트에 넣을 소스
├─ variants/                시그니처 변경 테스트용 (src 에 바로 넣지 말 것)
├─ encoding/                인코딩별 한글 주석 파일 (UTF-8 / UTF-8 BOM / CP949)
└─ tools/gen_large_file.py  대용량 C 파일 생성기
```

**프로젝트 설정**
- include 경로: `inc`, `inc/config`
- 소스: `src/*.c` 전체. `qa_compile_error.c`는 매크로를 정의하지 않으면 정상 빌드됩니다.
- `qa_global_stub.c`의 `ext_*` 함수 3개는 정의가 없어서 **스텁 없이는 링크 오류가 나는 게 정상**입니다.

## 체크리스트 항목별 매핑

| 체크리스트 ID | 파일 | 함수 / 방법 | 무엇을 보는지 |
|---|---|---|---|
| UT-001 | qa_include_macro.c | include 경로에서 `inc/config` 빼고 로드 | 누락된 헤더 이름이 오류 메시지에 나오는지 |
| UT-002 | qa_include_macro.c | `qa_macro_branch` + `QA_LEVEL`, `QA_FEATURE_CLAMP` | 매크로 설정에 따라 55 / 110 / 100 / 0 |
| UT-003 | (전체) | 폴더를 `C:\QA 테스트\한글 경로\...` 같은 곳에 복사해서 로드 | 한글·공백 경로 |
| UT-004, UT-027 | tools/gen_large_file.py | `python gen_large_file.py 2000` | 함수 2000개 파일 로드 시간, 측정 범위 한정 시 렉 |
| UT-005 | qa_func_kinds.c | `qa_static_add5`, `qa_inline_max`, `QA_SQUARE` | static / inline / 매크로 함수 인식 |
| UT-006 | qa_func_kinds.c | `qa_apply`, `qa_select_op`, `qa_varargs_sum` | 함수 포인터 인자·반환, 가변 인자 |
| UT-007 | qa_same_name_a.c / b.c | 두 파일의 static `qa_calc` | 같은 이름 함수가 섞이지 않는지 |
| UT-008, UT-024 | qa_types_input.c | `qa_u8_add`, `qa_s16_negate`, `qa_u32_mul`, `qa_u8_scale`, `qa_float_to_u16` | 경계값, 오버플로우 결과 표시 |
| UT-009 | qa_types_input.c | `qa_float_classify`, `qa_double_div` | NaN / ±Inf / -0.0 / 비정규수 입력·표시 |
| UT-010 | qa_types_input.c | `qa_ptr_sum`, `qa_matrix_trace`, `qa_ptr_out`, `qa_str_len` | NULL, 배열 일부 입력, 2차원 배열, 출력 포인터, 문자열 |
| UT-011 | qa_types_input.c | `qa_enum_index`, `qa_bitfield_set`, `qa_union_first_byte`, `qa_config_eval` | enum 범위 밖 값, bitfield 초과, union, 중첩 구조체 |
| UT-012 | qa_types_input.c | 위 함수들에 16진수·음수·지수·범위 초과·문자 입력 | 입력 검증 메시지 |
| UT-014~016 | qa_global_stub.c | `qa_control_step`, `qa_state_machine` | 전역/static 변수 입출력, 호출 순서별 스텁 반환값, 호출 횟수·인자 검증 |
| UT-017, ERR-001 | qa_compile_error.c | `QA_COMPILE_ERROR=1~7, 9` | 컴파일 오류 종류별 메시지·위치 |
| UT-018 | qa_runtime_error.c | `qa_infinite_loop`, `qa_loop_counter_overflow`, `qa_long_running` | 타임아웃 처리, 다음 TC 정상 실행 |
| UT-019 | qa_runtime_error.c | `qa_null_deref`, `qa_div_zero`, `qa_div_min_by_minus_one`, `qa_stack_overflow`, `qa_array_oob`, `qa_exit_call` | 크래시 종류별로 도구가 죽지 않고 원인을 표시하는지 |
| UT-020, ERR-014 | qa_runtime_error.c | `qa_long_running(4000000000)` 실행 중 중단 | 중단 후 결과가 섞이지 않는지 |
| UT-021~023 | qa_judge.c | `qa_judge_plus_one`, `qa_double_add`, `qa_float_accumulate`, `qa_judge_global_out`, `qa_judge_multi_out`, `qa_judge_struct_ret` | Fail 표시, 허용오차, 기대값 일부 비움 |
| UT-025~028, UI-016 | qa_coverage.c | `qa_cov_*` 7개 | 단축 평가, 삼항, 빈 else, switch, 루프, 도달 불가 코드, MC/DC |
| UT-032 | variants/qa_sig_change_v1.c → v2.c | v1 로 TC 작성 후 v2 로 교체 | 인자 추가·타입 변경·삭제·신규 함수 처리 |
| UI-015, UT-034 | encoding/*.c | 세 파일 각각 로드 | 한글 주석 깨짐, 하이라이트 줄 위치 |

## 크래시 예상 결과 (호스트 실행 기준)

| 함수 / 입력 | Linux gcc 에서 확인한 결과 | Windows 에서 흔히 보이는 이름 |
|---|---|---|
| `qa_infinite_loop(1)`, `qa_loop_counter_overflow(256)` | 끝나지 않음 (타임아웃) | 응답 없음 / Timeout |
| `qa_null_deref(NULL)` | Segmentation fault | Access violation (0xC0000005) |
| `qa_div_zero(10, 0)` | Floating point exception | Integer divide by zero (0xC0000094) |
| `qa_div_min_by_minus_one(-2147483648, -1)` | Floating point exception | Integer overflow (0xC0000095) |
| `qa_stack_overflow(10000000)` | Segmentation fault | Stack overflow (0xC00000FD) |
| `qa_array_oob(0x10000000)` | Segmentation fault | Access violation |
| `qa_exit_call(1)` | 프로세스가 종료 코드 3으로 끝남 | 동일 |
| `qa_exit_call(2)` | Aborted | abort() 메시지 / 0xC0000409 등 |

크래시 TC 는 앞뒤에 정상 TC 를 하나씩 두고 일괄 실행하면, "해당 TC만 실패하고 나머지는 정상 실행되는지"(UT-019, UT-020)를 한 번에 볼 수 있습니다.

## 코드 없이 만드는 오류 상황 (ERR 항목)

| ID | 만드는 방법 |
|---|---|
| ERR-004 | 컴파일러 경로 설정을 없는 폴더로 바꾸고 실행 |
| ERR-006 | 리포트 엑셀을 엑셀로 열어 둔 상태에서 같은 이름으로 내보내기 |
| ERR-007 | 폴더 속성을 읽기 전용으로 바꾸거나, 공간이 거의 없는 USB 에 저장 |
| ERR-008 | 프로젝트 파일 사본을 메모장으로 열어 일부 줄을 지우고 저장한 뒤 열기 |
| ERR-010 | TC 수정 후 저장 없이 X 버튼 |
| ERR-011 | TC 수정 중 작업 관리자에서 COVITA 프로세스 끝내기 → 재실행 |
| ERR-012 | 같은 프로젝트를 COVITA 두 개로 열고 양쪽에서 저장 |
| ERR-013 | TC 가 하나도 없는 함수에서 실행·리포트 내보내기 |

## 참고
- 소스 주석은 UTF-8(BOM 없음)입니다. COVITA 에서 한글 주석이 깨지면 그 자체가 UI-015 결함 후보이고,
  다른 테스트에 방해가 되면 `encoding/enc_cp949.c` 처럼 CP949 로 바꿔 저장해서 쓰면 됩니다.
- `qa_compile_error.c` 의 9번(경고만 발생)은 빌드가 성공해야 정상입니다.
- `qa_coverage.c` 의 `qa_cov_unreachable` 은 컴파일러가 "항상 거짓" 경고를 내는 것이 정상입니다.
