#ifndef EXCEPTIONINFO_H
#define EXCEPTIONINFO_H

#include <stdexcept>
#include <sstream>

class ExceptionInfo
{
public:
    ExceptionInfo() {}
    ~ExceptionInfo() {}

    template <typename Type>
    ExceptionInfo & operator << (const Type & value)
    {
        stream_ << value;
        return *this;
    }

    std::string str() const         { return stream_.str(); }
    operator std::string () const   { return stream_.str(); }

    enum ConvertToString
    {
        to_str
    };
    std::string operator >> (ConvertToString) { return stream_.str(); }

private:
    std::stringstream stream_;

    ExceptionInfo(const ExceptionInfo &);
    ExceptionInfo & operator = (ExceptionInfo &);
};

#endif // EXCEPTIONINFO_H
