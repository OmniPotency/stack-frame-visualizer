#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
using namespace std;
void visualizer()
{
    volatile uintptr_t bypass_key = 0x706669736C6F7665; //PFislove
    volatile uintptr_t bank_pin = 0x4269;
    volatile uintptr_t array[2] = {0xAAAAAAAAAAAAAAAA,0xBBBBBBBBBBBBBBBB};

    uintptr_t* RBP = (uintptr_t*) __builtin_frame_address(0);                    
    uintptr_t* ret_add = RBP + 1;
    cout<<"\n";
    cout<<"===== 1st Phase: Memory Before Corruption ====="<<endl;
    cout<<left<<setw(20)<<"Variable"<<" | "<<setw(18)<<"Address"<<" | "<<"Value"<<endl;
    for (uintptr_t* first = (uintptr_t*) &array[0]; first <= ret_add; first++)
    {
        string label = "Stack Padding";
        if (first == (uintptr_t*) &bank_pin) label = "Secret: Bank Pin";
        else if (first == (uintptr_t*) &bypass_key) label = "Secret: Password";
        else if (first == (uintptr_t*) &array[0]) label = "Array[0]";
        else if (first == (uintptr_t*) &array[1]) label = "Array[1]";
        else if (first == RBP) label = "Base Pointer";
        else if (first == ret_add) label = "Return Address";
        cout<<setw(20)<<label<<" | "<<setw(18)<<first<<" | "<<hex<<setw(16)<<*first<<dec<<endl;
    }
    cout<<"\n";
    cout<<"======== 2nd Phase : Overflow Execution ========"<<endl;
    int jump = ret_add - array;
    cout<<"The Target Jump Distance is: "<<jump<<" slots."<<endl;
    cout<<"Overwriting the return address with 0x0FADEDFADEDFADED..."<<endl;
    array[jump] = 0x0FADEDFADEDFADED;
    cout<<"\n";
    cout<<"====== 3rd Phase: Memory After Corruption ======"<<endl;
    cout<<"New Return Address: 0x"<<hex<<*ret_add<<dec<<endl;
    if (*ret_add == 0x0FADEDFADEDFADED)
    {
        cout<<"(: Return Address Manipulated :)"<<endl;
    }
    cout<<"Program Crash Imminent..."<<endl;
}
int main()
{
    cout<<"================================================"<<endl;
    cout<<"             Stack Frame Visualizer"<<endl;
    cout<<"        By: Haider Jalil & Asharab Tariq"<<endl;
    cout<<"================================================"<<endl;
    visualizer();
    cout<<"This is visible if crash fails"<<endl;
    return 0;
}