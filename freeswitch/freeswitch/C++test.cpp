#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib> // for system()

using namespace std;

// 音频文件路径
const string AUDIO_DIR = "/usr/local/freeswitch/sounds/en/us/callie/ivr/8000/";

// 播放音频函数
void playAudio(const string& filename) {
    string cmd = "play " + AUDIO_DIR + filename;
    system(cmd.c_str());
}

// 主菜单
void mainMenu() {
    playAudio("ivr-welcome.wav"); // 欢迎语音
    cout << "1. 查询余额\n";
    cout << "2. 修改密码\n";
    cout << "3. 人工服务\n";
}

// 处理用户输入
void handleInput(char input) {
    switch(input) {
        case '1':
            playAudio("ivr-please_try_again.wav");
            break;
        case '2':
            playAudio("ivr-press_key_of_prompt_to_modify.wav");
            break;
        default:
            playAudio("ivr-to_accept_press.wav");
    }
}

int main() {
    char input;
    
    while(true) {
        mainMenu();
        cin >> input;
        handleInput(input);
        
        // 询问是否继续
        playAudio("ivr-any_other_digit.wav");
        cin >> input;
        if(tolower(input) != 'y') {
            playAudio("ivr-call_rejected.wav");
            break;
        }
    }
    
    return 0;
}