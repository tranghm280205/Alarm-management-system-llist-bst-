#ifndef MODELS_H
#define MODELS_H

#include <time.h>

#define TAG_LEN   50
#define DESC_LEN  100

typedef struct {
    int   id;                          // ID của alarm
    char  tag[TAG_LEN];                // Tên thiết bị / kênh
    struct tm time;
    int   priority;                    // 1=High, 2=Medium, 3=Low
    char  description[DESC_LEN];       // Mô tả alarm
} Alarm;

#endif
