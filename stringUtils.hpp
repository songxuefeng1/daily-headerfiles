#ifndef STRING_UTILS_HPP
#define STRING_UTILS_HPP
#include <string>
#include <vector>
#include <algorithm>  // 用于isInclude的子串判断

// 命名空间：避免冲突，添加别名
namespace StringUtils {
    inline namespace st {}
}
namespace st = StringUtils;

namespace st {
    // 字符串分割：start/end为0开始的索引，[start, end)左闭右开，自动容错
    inline std::string split(const std::string& s, size_t start, size_t end);
    // 字符串拼接：支持自定义分隔符，默认无分隔符
    inline std::string join(const std::vector<std::string>& data, const std::string& sep = "");
    // 仿Python分割：支持连续分隔符，保留空字符串，修复末尾丢失问题
    inline std::vector<std::string> PythonSplit(const std::string& s, const char splitCh);
    // 子串包含判断：严格判断s中是否包含includeStr连续子串
    inline bool isInclude(const std::string& s, const std::string& includeStr);

    inline std::string split(const std::string& s, size_t start, size_t end) {
        // 自动容错：处理start<0、end>s.length()、start>end的情况
        start = std::min(start, s.length());
        end = std::min(end, s.length());
        start = std::min(start, end);
        return s.substr(start, end - start);  // 复用C++原生substr，高效且安全
    }

    inline std::string join(const std::vector<std::string>& data, const std::string& sep) {
        std::string res;
        for (size_t i = 0; i < data.size(); ++i) {
            if (i > 0) res += sep;
            res += data[i];
        }
        return res;
    }

    inline std::vector<std::string> PythonSplit(const std::string& s, const char splitCh) {
        std::vector<std::string> res;
        std::string temp;
        for (char c : s) {  // 范围for，更简洁
            if (c == splitCh) {
                res.push_back(temp);
                temp.clear();
            } else {
                temp += c;
            }
        }
        res.push_back(temp);  // 修复：添加最后一个字符串
        return res;
    }

    inline bool isInclude(const std::string& s, const std::string& includeStr) {
        // 边界条件：空串/子串更长，直接返回false
        if (includeStr.empty() || includeStr.length() > s.length()) {
            return false;
        }
        // 复用C++原生find，高效且正确：find返回子串起始索引，npos表示未找到
        return s.find(includeStr) != std::string::npos;
    }
}

#endif // STRING_UTILS_HPP