#pragma once
#include "DnsResolver.h"

namespace DnsLab
{
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm() { InitializeComponent(); }

    private:
        System::Windows::Forms::Label^ hostLabel;
        System::Windows::Forms::TextBox^ hostBox;
        System::Windows::Forms::Button^ resolveButton;
        System::Windows::Forms::ListBox^ addressList;
        System::Windows::Forms::Label^ statusLabel;
        System::ComponentModel::BackgroundWorker^ worker;

        void startSearch(System::Object^ sender, System::EventArgs^ e);
        void runSearch(System::Object^ sender, System::ComponentModel::DoWorkEventArgs^ e);
        void finishSearch(System::Object^ sender, System::ComponentModel::RunWorkerCompletedEventArgs^ e);

#pragma region Windows Form Designer generated code
        void InitializeComponent()
        {
            this->hostLabel = gcnew System::Windows::Forms::Label();
            this->hostBox = gcnew System::Windows::Forms::TextBox();
            this->resolveButton = gcnew System::Windows::Forms::Button();
            this->addressList = gcnew System::Windows::Forms::ListBox();
            this->statusLabel = gcnew System::Windows::Forms::Label();
            this->worker = gcnew System::ComponentModel::BackgroundWorker();
            this->SuspendLayout();

            this->hostLabel->Name = L"hostLabel";
            this->hostLabel->Text = L"Доменное имя";
            this->hostLabel->AutoSize = true;
            this->hostLabel->Location = System::Drawing::Point(12, 12);

            this->hostBox->Name = L"hostBox";
            this->hostBox->Text = L"www.yandex.ru";
            this->hostBox->Location = System::Drawing::Point(12, 34);
            this->hostBox->Size = System::Drawing::Size(287, 22);
            this->hostBox->TabIndex = 0;

            this->resolveButton->Name = L"resolveButton";
            this->resolveButton->Text = L"Найти IP";
            this->resolveButton->Location = System::Drawing::Point(310, 32);
            this->resolveButton->Size = System::Drawing::Size(100, 26);
            this->resolveButton->TabIndex = 1;
            this->resolveButton->Click += gcnew System::EventHandler(this, &MyForm::startSearch);

            this->addressList->Name = L"addressList";
            this->addressList->Location = System::Drawing::Point(12, 70);
            this->addressList->Size = System::Drawing::Size(398, 120);
            this->addressList->TabIndex = 2;

            this->statusLabel->Name = L"statusLabel";
            this->statusLabel->Text = L"Введите доменное имя и нажмите «Найти IP».";
            this->statusLabel->Location = System::Drawing::Point(12, 199);
            this->statusLabel->Size = System::Drawing::Size(398, 48);

            this->worker->DoWork += gcnew System::ComponentModel::DoWorkEventHandler(this, &MyForm::runSearch);
            this->worker->RunWorkerCompleted += gcnew System::ComponentModel::RunWorkerCompletedEventHandler(
                this, &MyForm::finishSearch);

            this->AcceptButton = this->resolveButton;
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->ClientSize = System::Drawing::Size(424, 252);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->Name = L"MyForm";
            this->Text = L"Поиск IP по доменному имени";
            this->Controls->Add(this->hostLabel);
            this->Controls->Add(this->hostBox);
            this->Controls->Add(this->resolveButton);
            this->Controls->Add(this->addressList);
            this->Controls->Add(this->statusLabel);
            this->ResumeLayout(false);
            this->PerformLayout();
        }
#pragma endregion
    };
}
