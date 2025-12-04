#ifndef __JSON_PARSER_H
#define __JSON_PARSER_H

#include <stdint.h>
#include "mydefine.h"
/**
 * @brief 从JSON字符串中提取data字段
 * @param json_str: 输入的JSON字符串
 * @param output: 输出缓冲区
 * @param output_size: 输出缓冲区大小
 * @return 成功返回1，失败返回0
 */
int json_get_data(const char *json_str, char *output, uint16_t output_size);

#endif
