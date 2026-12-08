/*
 * qa_config.h
 * UT-001 include 경로 확인용 헤더.
 * 일부러 inc/config/ 하위 폴더에 둠 -> 프로젝트 include 경로에 inc/config 를 추가해야 찾을 수 있음.
 */
#ifndef QA_CONFIG_H
#define QA_CONFIG_H

#define QA_CFG_LIMIT      (100)
#define QA_CFG_OFFSET     (5)

/* 아래 값은 프로젝트 전처리 설정에서 덮어써서 테스트 (UT-002) */
#ifndef QA_LEVEL
#define QA_LEVEL          (1)
#endif

#endif /* QA_CONFIG_H */
