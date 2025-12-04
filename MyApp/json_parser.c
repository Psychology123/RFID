#include "json_parser.h"
#include <string.h>

int json_get_data(const char *json_str, char *output, uint16_t output_size)
{ 
    // 第1步：找到 "data":"
    char *start = strstr(json_str, "\"data\":\"");
    if (start == NULL)
    {
        return 0;  // 没找到data字段
    }
    
    // 第2步：跳过 "data":" 这8个字符
    start += 8;
    
    // 第3步：找到结束的引号 "
    char *end = strchr(start, '"');
    if (end == NULL)
    {
        return 0;  // 格式错误
    }
    
    // 第4步：计算长度并复制
    uint16_t len = end - start;
    if (len >= output_size)
    {
        len = output_size - 1;
    }
    
    memcpy(output, start, len);
    output[len] = '\0';
    
    return 1;  // 成功
}
