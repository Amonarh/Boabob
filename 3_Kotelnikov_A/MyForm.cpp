#include "MyForm.h"
#include <vcclr.h>
#include <exception>

using namespace DnsLab;

void MyForm::startSearch(Object^, EventArgs^)
{
    if (worker->IsBusy)
        return;

    addressList->Items->Clear();
    hostBox->Enabled = false;
    resolveButton->Enabled = false;
    statusLabel->Text = L"Выполняется поиск…";
    worker->RunWorkerAsync(hostBox->Text);
}

void MyForm::runSearch(Object^, DoWorkEventArgs^ e)
{
    String^ input = safe_cast<String^>(e->Argument);
    try
    {
        DnsResolver resolver;
        pin_ptr<const wchar_t> text = PtrToStringChars(input);
        resolver.resolve(text, input->Length);
        if (*resolver.error())
            throw gcnew InvalidOperationException(gcnew String(resolver.error()));

        array<String^>^ addresses = gcnew array<String^>(resolver.count());
        for (int i = 0; i < addresses->Length; ++i)
            addresses[i] = gcnew String(resolver.address(i));
        e->Result = addresses;
    }
    catch (const std::exception&)
    {
        throw gcnew InvalidOperationException(L"Ошибка при выполнении запроса DNS.");
    }
}

void MyForm::finishSearch(Object^, RunWorkerCompletedEventArgs^ e)
{
    if (IsDisposed || Disposing)
        return;

    hostBox->Enabled = true;
    resolveButton->Enabled = true;
    if (e->Error != nullptr)
    {
        statusLabel->Text = e->Error->Message;
        return;
    }

    for each (String^ ip in safe_cast<array<String^>^>(e->Result))
        addressList->Items->Add(ip);
    statusLabel->Text = L"Найденные IP-адреса указаны в списке.";
}

namespace DnsLab
{
    ref class UiThread abstract sealed
    {
    public:
        static void ShowForm()
        {
            Application::EnableVisualStyles();
            Application::SetCompatibleTextRenderingDefault(false);
            Application::Run(gcnew MyForm());
        }
    };
}

int __cdecl runDnsForm()
{
    using namespace System::Threading;
    Thread^ ui = gcnew Thread(gcnew ThreadStart(&DnsLab::UiThread::ShowForm));
    ui->SetApartmentState(ApartmentState::STA);
    ui->Start();
    ui->Join();
    return 0;
}
