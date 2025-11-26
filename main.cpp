#include <iostream>
#include <string>
#include <syncstream>
#include <future>
#include <chrono>
using namespace std;

void quick(const string& name) {
    this_thread::sleep_for(chrono::seconds(1));
    osyncstream(cout) << name << " (quick)" << endl;
}

void slow(const string& name) {
    this_thread::sleep_for(chrono::seconds(7));
    osyncstream(cout) << name << " (slow)" << endl;
}

void work() {
    auto start = chrono::high_resolution_clock::now();

    future<void> fA1 = async(launch::async, slow, "A1");
    future<void> fB1 = async(launch::async, quick, "B1");

    fA1.wait();
    future<void> fA2 = async(launch::async, quick, "A2");

    fB1.wait();
    future<void> fB2 = async(launch::async, slow, "B2");

    fA2.wait();
    fB2.wait();

    future<void> fD = async(launch::async, quick, "D");
    future<void> fC = async(launch::async, quick, "C");

    fD.wait();
    future<void> fF = async(launch::async, quick, "F");

    fC.wait();
    fF.wait();

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;
    cout << "Time: " << elapsed.count() << " s\n";
}

int main() {
    work();
    cout << "Work is done!" << endl;
    return 0;
}