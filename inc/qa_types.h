/*
 * qa_types.h
 * COVITA QA 예시 코드 공통 자료형 / 구조체 / 외부 함수 선언
 */
#ifndef QA_TYPES_H
#define QA_TYPES_H

/* 차량 SW 스타일 기본 자료형 (typedef 해석 확인용) */
typedef unsigned char      uint8;
typedef signed char        sint8;
typedef unsigned short     uint16;
typedef signed short       sint16;
typedef unsigned int       uint32;
typedef signed int         sint32;
typedef float              float32;
typedef double             float64;
typedef uint8              boolean;

#ifndef TRUE
#define TRUE   ((boolean)1u)
#endif
#ifndef FALSE
#define FALSE  ((boolean)0u)
#endif
#ifndef NULL_PTR
#define NULL_PTR ((void *)0)
#endif

/* ---------- UT-011 : enum / bitfield / union / 중첩 구조체 ---------- */
typedef enum
{
    QA_MODE_OFF   = 0,
    QA_MODE_IDLE  = 1,
    QA_MODE_RUN   = 5,      /* 연속되지 않은 값 */
    QA_MODE_ERROR = 0xFF
} QA_Mode_t;

typedef struct
{
    uint8 enable   : 1;     /* 0~1  */
    uint8 level    : 3;     /* 0~7  */
    uint8 reserved : 4;     /* 0~15 */
} QA_Flags_t;

typedef union
{
    uint32 raw;
    uint8  bytes[4];
    struct
    {
        uint16 lo;
        uint16 hi;
    } word;
} QA_Packet_t;

typedef struct
{
    sint16 x;
    sint16 y;
} QA_Point_t;

typedef struct
{
    QA_Mode_t  mode;
    QA_Flags_t flags;
    QA_Point_t pts[3];      /* 구조체 배열 */
    QA_Packet_t pkt;
    float32    gain;
} QA_Config_t;

/* ---------- UT-014~016 : 정의가 없는 외부 함수 (스텁 필요) ---------- */
extern uint16 ext_read_sensor(uint8 ch);
extern void   ext_write_actuator(uint16 value);
extern boolean ext_is_ready(void);

#endif /* QA_TYPES_H */
