session:answer()

welcome = "ivr/ivr-welcome_to_freeswitch.wav"
menu = "ivr/ivr-this_ivr_will_let_you_test_features.wav"
--
grammar = "hello"
no_input_timeout = 80000
recognition_timeout = 80000
confidence_threshold = 0.2
--
session:streamFile(welcome)

tryagain = 1
 while (tryagain == 1) do
 --
       session:execute("play_and_detect_speech", menu .. " detect:unimrcp {start-input-timers=false,no-input-timeout=" .. no_input_timeout .. ",recognition-timeout=" .. recognition_timeout .. "} " .. grammar)
       xml = session:getVariable('detect_speech_result')


 --
       if (xml == nil) then
               freeswitch.consoleLog("CRIT","Result is 'nil'\n")
               tryagain = 0
       else
               freeswitch.consoleLog("CRIT","Result is '" .. xml .. "'\n")
              
            local instance_start_tag = "<instance>"
            local instance_end_tag = "</instance>"
            local start_pos = string.find(xml, instance_start_tag, 1, true)
            if start_pos then
                  local content_start = start_pos + string.len(instance_start_tag)
                  local end_pos = string.find(xml, instance_end_tag, content_start, true)
                  if end_pos then
                        recognized_text = string.sub(xml, content_start, end_pos - 1)
                        freeswitch.consoleLog("INFO", "Extracted text from <instance>: " .. recognized_text .. "\n")
                  else
                        freeswitch.consoleLog("ERR", "Could not find closing </instance> tag for '" .. xml .. "'\n")
                  end
            else
                  freeswitch.consoleLog("ERR", "Could not find opening <instance> tag for '" .. xml .. "'\n")
            end

            if recognized_text ~= "" then

                  session:set_tts_params("unimrcp", "xiaofang");

                  session:speak("你刚才说的是：" .. recognized_text)
            else

                  session:speak("对不起，我没有听清楚您具体说了什么。")
            end
               tryagain = 0
    end
end
 --
 -- put logic to forward call here
 --
 session:sleep(250)


 session:hangup()