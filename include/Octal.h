#ifndef OCTAL_H
#define OCTAL_H

#include <string>
#include <cstddef>

class Octal {
public:
    Octal();
    Octal(const std::string& str);
    Octal(const unsigned char* digits, size_t size);

    Octal(const Octal& other);
    Octal(Octal&& other) noexcept;
    Octal& operator=(const Octal& other);
    Octal& operator=(Octal&& other) noexcept;

    ~Octal();

    Octal operator+(const Octal& rhs) const;
    Octal operator-(const Octal& rhs) const;
    Octal operator*(const Octal& rhs) const;
    bool operator==(const Octal& rhs) const;
    bool operator!=(const Octal& rhs) const;
    bool operator<(const Octal& rhs) const;
    bool operator>(const Octal& rhs) const;
    bool operator<=(const Octal& rhs) const;
    bool operator>=(const Octal& rhs) const;

    std::string toString() const;
    size_t size() const;
    unsigned char* data() const;
    
    Octal withLeadingZeros(size_t size) const;

private:
    unsigned char* digits_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t newCapacity);
    void push_back(unsigned char digit);
    void pop_back();
    void insert_at_begin(size_t count, unsigned char digit);
    void resize(size_t newSize, unsigned char fill = 0);
    void normalize();
    bool isValidOctalDigit(unsigned char digit) const;
    void copyFrom(const unsigned char* src, size_t count);
    
};

#endif