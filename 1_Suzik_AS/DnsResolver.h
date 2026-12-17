#pragma once

struct DnsResult;

class DnsResolver
{
public:
    DnsResolver();
    ~DnsResolver();
    void resolve(const wchar_t* text, int length);
    int count() const;
    const char* address(int index) const;
    const wchar_t* error() const;

private:
    DnsResolver(const DnsResolver&) = delete;
    DnsResolver& operator=(const DnsResolver&) = delete;
    DnsResult* result;
};
