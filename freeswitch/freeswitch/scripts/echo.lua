-- 假设已经在 dialplan 中加载了这个 Lua 脚本，例如：
-- <extension name="voice_loop">
--   <condition field="destination_number" expression="^1001$">
--     <action application="lua" data="your_script_name.lua"/>
--   </condition>
-- </extension>

function main(session)
    session:answer()

    -- 配置识别参数
    local no_input_timeout = "5000" -- 5秒无输入超时
    local recognition_timeout = "10000" -- 10秒识别超时
    local grammar = "hello|world|test|free|switch" -- 示例语法，你可以根据需要修改

    -- 播放提示语，并允许用户输入
    -- 这里的 menu 参数可以是你想要播放的提示音，例如 "ivr/ivr-please_speak_now.wav"
    -- 如果你不想播放提示音，可以将其设置为空字符串 ""
    local menu = "ivr/ivr-welcome_to_freeswitch.wav"

    -- 循环3次
    for i = 1, 3 do
        session:set_tts_params("unimrcp", "xiaofang") -- 确保 TTS 引擎已设置

        -- 播放提示音（可选）
        if menu and menu ~= "" then
            session:streamFile(menu)
        end

        -- 播放提示用户输入内容的TTS（可选，可以不加，或者换成更简单的提示）
        -- session:speak("请说一句话")

        -- 执行语音识别，并尝试匹配语法
        -- 注意：play_and_detect_speech 会先播放 menu，然后开始识别
        -- 如果你不想先播放 menu ，可以将 menu 留空，或者使用 session:execute("detect_speech", ...)
        -- 但是 play_and_detect_speech 更方便，因为它包含了播放和识别的流程
        session:execute("play_and_detect_speech", menu .. " detect:unimrcp {start-input-timers=false,no-input-timeout=" .. no_input_timeout .. ",recognition-timeout=" .. recognition_timeout .. "} " .. grammar)

        -- 获取识别结果
        local result = session:getVariable("detect_speech_result")

        -- 检查识别结果
        if result then
            fs.log("info", "Speech recognition result (loop " .. i .. "): " .. result)

            -- 提取识别到的具体词语
            local recognized_text = ""
            -- unimrcp 的结果可能是一个XML字符串，我们需要解析它来获取识别到的词
            -- 简单的解析方式，更多复杂情况需要XML解析库
            if string.find(result, "<value term=\"", 1, true) then
                local term_start = string.find(result, "<value term=\"", 1, true) + string.len("<value term=\"")
                local term_end = string.find(result, "\"", term_start, true)
                if term_end then
                    recognized_text = string.sub(result, term_start, term_end - 1)
                end
            end
            -- 如果没有匹配到预设语法，或者识别失败，recognized_text 可能为空

            if recognized_text ~= "" then
                -- 用户说了有效的内容，执行重复
                -- 使用 speak() 方法让 TTS 引擎重复说出识别到的内容
                local tts_text = "你刚才说了：" .. recognized_text
                session:speak(tts_text)
                fs.log("info", "Speaker said: " .. recognized_text)
            else
                -- 没有识别到有效内容
                session:speak("抱歉，我没有听清楚。")
                fs.log("info", "No valid speech recognized (loop " .. i .. ")")
            end
        else
            -- 没有获取到 detect_speech_result 变量（通常是超时或没有进行识别）
            session:speak("抱歉，我没有听到声音。")
            fs.log("info", "No speech result variable obtained (loop " .. i .. ")")
        end

        -- 在每次循环的末尾，给用户一点思考时间，或者为下次循环做准备
        -- 可以选择 break 或者 continue 逻辑
        -- 这里为了让用户听完重复，稍微暂停一下
        session:sleep(1000) -- 暂停1秒

        -- 如果是最后一次循环，可以给用户一个结束语
        if i == 3 then
            session:streamFile("ivr/ivr-goodbye.wav") -- 示意的结束语
        end
    end

    return "success" -- 表示脚本执行成功
end
