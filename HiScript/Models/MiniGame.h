#pragma once
using namespace System;
using namespace System::Collections::Generic;

namespace HiScript {

    public ref class MiniGame {
    public:
        property String^ Type;    // "fill_blank"
        property String^ Code;
        property String^ Blank;   // correct answer
        property List<String^>^ Options;

        MiniGame() {
            Options = gcnew List<String^>();
        }
    };
}
