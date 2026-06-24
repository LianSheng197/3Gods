# 3Gods

Ref: [【討論】拯救地球 （程式設計板）](https://forum.gamer.com.tw/C.php?bsn=60292&snA=8784)

這個專案實作了三神問題的萬用解，核心解析流程在 `main.cpp` 的 `parseGodTypes()`。

## 參考位置

- `parseGodTypes()`   
  (`main.cpp:477`)   
  ```cpp
    /// 解析三位神的身份
    /// \param gods 要被解析的三位神
    /// \return 三位神的身份
    optional<vector<GodType>> parseGodTypes(
                 const vector<shared_ptr<God>> &gods) const
    {
        // 先列出三神身份的全部排列，作為初始候選集合。
        const vector<GodState> states = buildAllStates();
        // 題目允許的問句格式固定，因此可先枚舉所有合法問題。
        const vector<Question> questions = buildAllQuestions();
        map<SearchKey, int, SearchKeyLess> memo;

        int currentMask = (1 << static_cast<int>(states.size())) - 1;
        int remainingQuestions = 3;

        // 每一步都搜尋一個「無論回答是 ozo 或 ulu，都還能在剩餘題數內解完」
        // 的問題，並依實際回答縮小候選集合。
        while (remainingQuestions > 0 &&
               countStatesInMask(currentMask,
                                 static_cast<int>(states.size())) > 1)
        {
            const int questionIndex = findUniversalQuestion(
                    currentMask, remainingQuestions, states, questions, memo);
            if (questionIndex < 0)
            {
                cout << "這個狀態下找不到保證解出的提問策略。" << endl;
                return nullopt;
            }

            const Question &question = questions[questionIndex];
            cout << "問題 "
                 << (4 - remainingQuestions) << "：" << endl;
            printQuestionSummary(question);

            const God &askGod = *gods[question.askGodIndex];
            const God &targetGod = *gods[question.targetGodIndex];
            optional<GodAnswer> trueAnswer = askGod.askGodAnswer(
                    targetGod, question.guessType, question.guessAnswer);

            if (trueAnswer == nullopt)
            {
                cout << "你向神的提問次數用完了，地球也完蛋了" << endl;
                return nullopt;
            }

            cout << "得到的回答為："
                 << godAnswerToString[*trueAnswer]
                 << endl
                 << endl;

            // 用這次回答過濾掉不可能的排列，直到只剩唯一答案。
            currentMask = getNextMask(currentMask, states, question, *trueAnswer);
            --remainingQuestions;
        }

        // 當候選集合只剩一個排列時，該排列就是三位神的最終身份。
        optional<GodState> finalState = getUniqueStateFromMask(currentMask, states);
        if (finalState == nullopt)
        {
            cout << "萬能解析程序失敗，仍然無法唯一鎖定三位神。" << endl;
            return nullopt;
        }

        return vector<GodType>(finalState->begin(), finalState->end());
    }
  ```

- 心智圖 / 設計邏輯：  
  (`docs/三神問題萬用解設計邏輯.drawio.xml`)  
  -> 用 draw.io / diagrams.net 開啟。

- 完整真值表：  
  (`docs/truth-tables.html`)

## 說明

- `parseGodTypes()` 是目前的自動求解核心，負責在三次提問限制內收斂出唯一身份排列。
- `docs/三神問題萬用解設計邏輯.drawio.xml` 用來看整體心智圖與解題流程。
- `docs/truth-tables.html` 列出目前程式模型下所有合法問題與所有身份排列對應的完整真值表。

## 已修正問題

- 已明確修正亂數變數／亂數來源混用問題。
- 原本程式同時混用 `rand()/srand()` 與 `mt19937`，會讓神語言初始化、變化之神回答、以及三神洗牌使用不同亂數機制。  
  -> 已統一改寫成 `mt19937` 亂數引擎，避免洗牌看起來失效或不同隨機流程彼此干擾。
- 已將原版只支援 Windows 的 `pause` 收尾行為改成跨平台版本  
  -> 在 Windows 仍維持原本的 `system("pause")` 體驗，其他平台則改成等待使用者按下 Enter，再結束程式。

## 免責聲明

- `run.sh` 與 `batch-test.sh` 是以 Linux 環境為前提撰寫的執行與測試流程。
- 雖然主程式本身已補上跨平台的結尾等待處理，但腳本層仍以 Linux 常見工具與路徑習慣為主。
- `batch-test.log` 是我在 Linux 環境中實際執行 `batch-test.sh` 所產生的測試紀錄，不是手動編寫的示意內容。
- 實際測試使用的編譯工具版本為 `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`。
