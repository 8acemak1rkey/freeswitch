-- 获取会话UUID
freeswitch.consoleLog("INFO", "1111111111111111111111111111")
local uuid = argv[1]
local session = freeswitch.Session(uuid)

if session:ready() then
  freeswitch.consoleLog("INFO", "==== 1020已接听，开始播放语音 ====\n")
  session:execute("playback", "/usr/local/freeswitch/sounds/en/us/callie/ivr/8000/ivr-record_short_greeting.wav")
end