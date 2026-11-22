#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    cout << "正在编译中..." << endl;
    // -Wall 可提早暴露潜在警告，指定 -std=c++17 避免环境默认版本差异
    if (system("g++ gen.cpp -o gen -O2 -std=c++17") != 0 ||
        system("g++ toc.cpp -o my -O2 -std=c++17") != 0 ||
        system("g++ main.cpp -o bf -O2 -std=c++17") != 0) {
        cerr << "❌ 编译失败！请检查源文件。" << endl;
        return 1;
    }
    cout << "✅ 编译成功，开始对拍！\n" << endl;

    int max_tests = 100000;
    for (int i = 1; i <= max_tests; ++i) {
        // 将测试轮数作为种子参数传给 gen，防止 1 秒内生成重复数据
        string gen_cmd = "./gen " + to_string(i) + " > in.txt";
        if (system(gen_cmd.c_str()) != 0) {
            cerr << "\n❌ 数据生成器 (gen) 崩溃！" << endl;
            return 1;
        }

        // 运行暴力程序并检查是否正常退出
        if (system("./bf < in.txt > bf.out") != 0) {
            cerr << "\n❌ 暴力程序 (bf) 发生运行时错误 (RE)！" << endl;
            return 1;
        }

        // 运行待测程序并检查是否 RE (如段错误、除以零)
        if (system("./my < in.txt > my.out") != 0) {
            cout << "\n\n❌ Runtime Error on Test " << i << "!" << endl;
            cout << "----------------------------------------" << endl;
            cout << "【崩溃时的输入数据 in.txt (前20行)】:" << endl;
            system("head -n 20 in.txt");
            cout << "----------------------------------------" << endl;
            return 0; // 发现崩溃，立即退出
        }

        // diff -Z 忽略行末空格，-B 忽略空行
        if (system("diff -Z -B bf.out my.out > /dev/null") != 0) {
            cout << "\n\n❌ Wrong Answer on Test " << i << "!" << endl;
            cout << "----------------------------------------" << endl;
            cout << "【输入数据 in.txt (前20行)】:" << endl;
            system("head -n 20 in.txt");
            cout << "----------------------------------------" << endl;
            cout << "【标准输出 bf.out (前20行)】:" << endl;
            system("head -n 20 bf.out");
            cout << "----------------------------------------" << endl;
            cout << "【你的输出 my.out (前20行)】:" << endl;
            system("head -n 20 my.out");
            cout << "----------------------------------------" << endl;
            return 0; // 发现错误，立刻停止对拍
        }

        cout << "\r✅ Accepted on Test " << i << " / " << max_tests << flush;
    }

    cout << "\n🎉 对拍结束，未发现问题！" << endl;
    return 0;
}
