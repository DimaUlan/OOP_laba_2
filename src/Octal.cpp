#include "Octal.h"
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include <iostream>

Octal::Octal() : digits_(nullptr), size_(0), capacity_(0) {}


void Octal::reallocate(size_t newCapacity) {
    unsigned char* newDigits = new unsigned char[newCapacity];
    for (size_t i = 0; i < size_; ++i) {
        newDigits[i] = digits_[i];
    }
    delete[] digits_;
    digits_ = newDigits;
    capacity_ = newCapacity;
}

void Octal::push_back(unsigned char digit) {
    if (size_ >= capacity_) {
        size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;
        reallocate(newCapacity);
    }
    digits_[size_++] = digit;
}

void Octal::pop_back() {
    if (size_ > 0) {
        --size_;
    }
}

void Octal::insert_at_begin(size_t count, unsigned char digit) {
    size_t newSize = size_ + count;
    if (newSize > capacity_) {
        size_t newCapacity = capacity_ == 0 ? count : std::max(capacity_ * 2, newSize);
        reallocate(newCapacity);
    }
    
    for (size_t i = size_; i-- > 0; ) {
        digits_[i + count] = digits_[i];
    }
    
    for (size_t i = 0; i < count; ++i) {
        digits_[i] = digit;
    }
    
    size_ = newSize;
}

void Octal::resize(size_t newSize, unsigned char fill) {
    if (newSize > capacity_) {
        reallocate(newSize);
    }
    
    if (newSize > size_) {
        for (size_t i = size_; i < newSize; ++i) {
            digits_[i] = fill;
        }
    }
    
    size_ = newSize;
}

void Octal::copyFrom(const unsigned char* src, size_t count) {
    delete[] digits_;
    if (count > 0) {
        digits_ = new unsigned char[count];
        for (size_t i = 0; i < count; ++i) {
            digits_[i] = src[i];
        }
        size_ = count;
        capacity_ = count;
    } else {
        digits_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
}

Octal::Octal(const std::string& str) : digits_(nullptr), size_(0), capacity_(0) {
    size_t firstDigitPos = str.find_first_not_of('0');
    
    std::string effectiveStr;
    if (firstDigitPos == std::string::npos) {
        effectiveStr = "0";
    } else {
        effectiveStr = str.substr(firstDigitPos);
    }
    
    for (char ch : str) {
        if (!isValidOctalDigit(ch - '0')) {
            delete[] digits_;
            throw std::invalid_argument("error");
        }
        push_back(ch - '0');
    }
    
    for (size_t i = 0; i < size_ / 2; ++i) {
        unsigned char temp = digits_[i];
        digits_[i] = digits_[size_ - 1 - i];
        digits_[size_ - 1 - i] = temp;
    }
    
    normalize();
}

Octal::Octal(const unsigned char* digits, size_t size) : digits_(nullptr), size_(0), capacity_(0) {
    for (size_t i = 0; i < size; ++i) {
        if (!isValidOctalDigit(digits[i])) {
            delete[] digits_;
            throw std::invalid_argument("error");
        }
        push_back(digits[i]);
    }
    normalize();
}

Octal::Octal(const Octal& other) : digits_(nullptr), size_(0), capacity_(0) {
    copyFrom(other.digits_, other.size_);
}

Octal::Octal(Octal&& other) noexcept 
    : digits_(other.digits_), size_(other.size_), capacity_(other.capacity_) {
    other.digits_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

Octal& Octal::operator=(const Octal& other) {
    if (this != &other) {
        copyFrom(other.digits_, other.size_);
    }
    return *this;
}

Octal& Octal::operator=(Octal&& other) noexcept {
    if (this != &other) {
        delete[] digits_;
        digits_ = other.digits_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        
        other.digits_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Octal::~Octal() {
    delete[] digits_;
}

size_t Octal::size() const {
    return size_;
}

unsigned char* Octal::data() const {
    return digits_;
}

Octal Octal::operator+(const Octal& rhs) const {
    size_t maxSize = std::max(size_, rhs.size_);
    
    Octal lhsCopy = this->withLeadingZeros(maxSize);
    Octal rhsCopy = rhs.withLeadingZeros(maxSize);
    
    Octal result;
    unsigned char carry = 0;
    
    for (size_t i = 0; i < maxSize; ++i) {
        unsigned char sum = lhsCopy.digits_[i] + rhsCopy.digits_[i] + carry;
        if (sum >= 8) {
            sum -= 8;
            carry = 1;
        } else {
            carry = 0;
        }
        result.push_back(sum);
    }
    if (carry) {
        result.push_back(carry);
    }
    return result;
}

Octal Octal::operator-(const Octal& rhs) const {
    if (*this < rhs) {
        throw std::invalid_argument("error");
    }
    
    size_t maxSize = std::max(size_, rhs.size_);
    Octal lhsCopy = this->withLeadingZeros(maxSize);
    Octal rhsCopy = rhs.withLeadingZeros(maxSize);
    
    Octal result;
    int borrow = 0;
    
    for (size_t i = 0; i < maxSize; ++i) {
        int diff = lhsCopy.digits_[i] - rhsCopy.digits_[i] - borrow;
        if (diff < 0) {
            diff += 8;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.push_back(static_cast<unsigned char>(diff));
    }
    
    result.normalize();
    return result;
}

Octal Octal::operator*(const Octal& rhs) const {
    static Octal zero("0");
    if (*this == zero || rhs == zero) {
        return zero;
    }
    
    Octal result("0");
    
    for (size_t i = 0; i < rhs.size_; ++i) {
        unsigned char multiplierDigit = rhs.digits_[i];
        if (multiplierDigit == 0) continue;
        
        Octal partialProduct;
        unsigned char carry = 0;
        
        for (size_t j = 0; j < size_; ++j) {
            unsigned char product = digits_[j] * multiplierDigit + carry;
            partialProduct.push_back(product % 8);
            carry = product / 8;
        }
        if (carry) {
            partialProduct.push_back(carry);
        }
        
        partialProduct.insert_at_begin(i, 0);
        result = result + partialProduct;
    }
    
    return result;
}

bool Octal::operator==(const Octal& rhs) const {
    if (size_ != rhs.size_) return false;
    for (size_t i = 0; i < size_; ++i) {
        if (digits_[i] != rhs.digits_[i]) return false;
    }
    return true;
}

bool Octal::operator!=(const Octal& rhs) const {
    return !(*this == rhs);
}

bool Octal::operator<(const Octal& rhs) const {
    if (size_ != rhs.size_) {
        return size_ < rhs.size_;
    }
    for (size_t i = size_; i-- > 0;) {
        if (digits_[i] != rhs.digits_[i]) {
            return digits_[i] < rhs.digits_[i];
        }
    }
    return false;
}

bool Octal::operator>(const Octal& rhs) const {
    return rhs < *this;
}

bool Octal::operator<=(const Octal& rhs) const {
    return !(*this > rhs);
}

bool Octal::operator>=(const Octal& rhs) const {
    return !(*this < rhs);
}

std::string Octal::toString() const {
    std::string str;
    for (size_t i = size_; i-- > 0;) {
        str += digits_[i] + '0';
    }
    return str;
}

void Octal::normalize() {
    while (size_ > 1 && digits_[size_ - 1] == 0) {
        pop_back();
    }
}

bool Octal::isValidOctalDigit(unsigned char digit) const {
    return digit < 8;
}

Octal Octal::withLeadingZeros(size_t size) const {
    Octal result(*this);
    if (size > result.size_) {
        result.resize(size, 0);
    }
    return result;
}