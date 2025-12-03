#ifndef TEXT_PROCESSOR_H
#define TEXT_PROCESSOR_H

#include <string>
#include <unordered_set>

class TextProcessor {
public:
    TextProcessor();
    
    // 读取文件内容
    std::string readFile(const std::string& filename) const;
    
    // 预处理文本：转换小写、移除标点符号和数字、压缩空白字符、过滤停用词
    std::string preprocessText(const std::string& text) const;
    
private:
    // 检查是否为停用词
    bool isStopWord(const std::string& word) const;
    
    std::unordered_set<std::string> stopWords;
};

#endif // TEXT_PROCESSOR_H