#include "DnsResolver.h"
#include <algorithm>
#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>

#include <string>
#include <vector>

struct DnsResult
{
    std::wstring error;
    std::vector<std::string> addresses;
};

namespace
{
    using boost::asio::ip::tcp;

    void collect(DnsResult& result, const boost::system::error_code& error,
                 tcp::resolver::iterator current)
    {
        if (error)
        {
            result.error = L"Не удалось определить IP-адрес. Код ошибки: "
                         + std::to_wstring(error.value());
            return;
        }

        tcp::resolver::iterator end;
        for (; current != end; ++current)
        {
            tcp::endpoint endpoint = *current;
            std::string ip = endpoint.address().to_string();
            if (std::find(result.addresses.begin(), result.addresses.end(), ip)
                == result.addresses.end())
                result.addresses.push_back(ip);
        }
        if (result.addresses.empty())
            result.error = L"Для этого имени адресов не найдено.";
    }
}

DnsResolver::DnsResolver() : result(new DnsResult) {}
DnsResolver::~DnsResolver() { delete result; }

int DnsResolver::count() const
{
    return static_cast<int>(result->addresses.size());
}

const char* DnsResolver::address(int index) const
{
    return result->addresses.at(index).c_str();
}

const wchar_t* DnsResolver::error() const
{
    return result->error.c_str();
}

void DnsResolver::resolve(const wchar_t* text, int length)
{
    result->addresses.clear();
    result->error.clear();
    const std::wstring input(text, length);
    const std::wstring spaces = L" \t\r\n";
    std::wstring::size_type first = input.find_first_not_of(spaces);
    if (first == std::wstring::npos)
    {
        result->error = L"Введите доменное имя.";
        return;
    }

    std::wstring::size_type last = input.find_last_not_of(spaces);
    std::string host;
    for (std::wstring::size_type i = first; i <= last; ++i)
    {
        wchar_t c = input[i];
        if (!((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') ||
              (c >= L'0' && c <= L'9') || c == L'-' || c == L'.'))
        {
            result->error = L"Введите имя без протокола, пути и порта. "
                           L"Для домена на кириллице используйте Punycode.";
            return;
        }
        host += static_cast<char>(c);
    }

    boost::asio::io_service service;
    tcp::resolver resolver(service);
    tcp::resolver::query query(host, "http");
    resolver.async_resolve(query, boost::bind(&collect, boost::ref(*result),
        boost::placeholders::_1, boost::placeholders::_2));
    service.run();
}
