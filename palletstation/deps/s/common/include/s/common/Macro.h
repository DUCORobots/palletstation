#pragma once
#include "s/common/S.h"

#include <iostream>
#include <spdlog/fmt/fmt.h>

#define S_FILE (strrchr(__FILE__, '/') ? (strrchr(__FILE__, '/') + 1) : __FILE__)
#define S_LINE __LINE__

#ifdef S_BUILD_DEBUG
#define S_FORMAT_MESSAGE(ostreamExpression, ...)                                  \
    ({                                                                            \
        std::stringstream _st_;                                                   \
        _st_ << ostreamExpression;                                                \
        std::string       _s_ = fmt::format(_st_.str().c_str(), ##__VA_ARGS__);   \
        std::stringstream _st_file_line_;                                         \
        _st_file_line_ << _s_;                                                    \
        _st_file_line_ << "//{}:{}";                                              \
        s::common::Message message(_st_file_line_.str().c_str(), S_FILE, S_LINE); \
        message;                                                                  \
    })
#else
#define S_FORMAT_MESSAGE(ostreamExpression, ...)                                 \
    ({                                                                           \
        std::stringstream _st_;                                                  \
        _st_ << ostreamExpression;                                               \
        std::string        _s_ = fmt::format(_st_.str().c_str(), ##__VA_ARGS__); \
        s::common::Message message(_s_);                                         \
        message;                                                                 \
    })
#endif

#define S_THROW(ostreamExpression, ...)                                                 \
    do                                                                                  \
    {                                                                                   \
        throw s::common::Exception(S_FORMAT_MESSAGE(ostreamExpression, ##__VA_ARGS__)); \
    } while(0)

#define S_THROW_ID(id, ostreamExpression, ...)                                              \
    do                                                                                      \
    {                                                                                       \
        throw s::common::Exception(id, S_FORMAT_MESSAGE(ostreamExpression, ##__VA_ARGS__)); \
    } while(0)

#define S_ASSERT(MSG)                  \
    do                                 \
    {                                  \
        std::cout << MSG << std::endl; \
        assert(0);                     \
    } while(0)

#define S_ASSERT_UB()                    \
    do                                   \
    {                                    \
        S_ASSERT("unexpected behavior"); \
    } while(0)

#define S_PTR(TYPE)                    \
    typedef std::shared_ptr<TYPE> Ptr; \
    typedef std::weak_ptr<TYPE>   WPtr;
