/** @file StringUtil.h
 *  @brief Utility class for std::string
 *  @author Zuo Fangrui
 *  @date 2020.06.30
 *  @version
 *  @copyright Copyright(C)2020,SIASUN CO.,LTD.
 */

#ifndef S_COMMON_STRINGUTIL_H
#define S_COMMON_STRINGUTIL_H

#include <string>
#include <vector>

namespace s { namespace common {

    /**
     * @brief 字符串操作工具
     */
    class StringUtil
    {
    public:

        static bool isAbsoluteFileName(const std::string& file);

        static std::string replaceBackslash(const std::string& file);

		static std::string removeWhiteSpace(const std::string& str);

        static std::string getDirectoryName(const std::string& path);

        static std::string getRelativeDirectoryName(const std::string& path, std::string dir_name);

		static std::string getFileName(const std::string& pathAndFileName);

        static std::string getFileExtension(const std::string& filename);

        static std::string toUpper(const std::string& str);

        static std::string toLower(const std::string& str);

        static std::string quote(const std::string& str);

        static std::vector<std::string> words(const std::string& str);

        static std::pair<bool, double> toDouble(const std::string& str);

        static std::pair<bool, int> toInt(const std::string& str);

		static std::pair<bool, unsigned int> toUInt(const std::string& str);

		static std::pair<bool, long> toLong(const std::string& str);

		static std::pair<bool, unsigned long> toULong(const std::string& str);

        static std::pair<bool, std::vector<double> > toDoubles(
            const std::vector<std::string>& words);

        static std::pair<bool, std::vector<int> > toInts(const std::vector<std::string>& words);

        static std::pair<bool, std::vector<unsigned int> > toUInts(const std::vector<std::string>& words);

		static std::pair<bool, std::vector<long> > toLongs(const std::vector<std::string>& words);

		static std::pair<bool, std::vector<unsigned long> > toULongs(const std::vector<std::string>& words);

		static std::string patternToRegEx(const std::string& pattern);

        static std::string ranName(const std::string& prefix);

        static std::vector<std::string> split(const std::string& str, const std::string& delim);

        static void clearBytes(char *msg, unsigned int index, long length);
        static std::string currentTime();
        static void doubleQuotes(std::string &source);
        static std::string extractLastPath(const std::string& msg, const std::string &target);

        static std::string midstr(std::string oldstr, std::string startstr, std::string endstr);
	};

    typedef std::pair<std::string, std::string> StringPair;

    typedef std::vector<StringPair> StringPairList;

}}

#endif // S_COMMON_STRINGUTIL_H
