#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <ctime>
#include <algorithm>
#include <array>
#include <map>
#include <memory>
#include <ctime>
#include <limits>
#include <optional>

using namespace std;

mt19937 &getRandomEngine()
{
    static mt19937 engine(random_device{}());
    return engine;
}

int getRandomInt(int minValue, int maxValue)
{
    uniform_int_distribution<int> dist(minValue, maxValue);
    return dist(getRandomEngine());
}

// 定義神的類型列舉
enum GodType
{
    TRUTH, // 真實之神 - 只說真話
    LIES,  // 謊言之神 - 只說假話
    RANDOM // 變化之神 - 真假話都可能說
};

// 定義神的類型到類型名稱的對應
map<GodType, string> godTypeToString{
    {TRUTH, "真實之神"},
    {LIES, "謊言之神"},
    {RANDOM, "變化之神"}};

// 定義神的回答選項列舉
enum GodAnswer
{
    // 兩者互斥
    OZO, // 可能是可能否
    ULU  // 可能是可能否
};

// 定義神的回答到字串的對應
map<GodAnswer, string> godAnswerToString{
    {OZO, "ozo"},
    {ULU, "ulu"}};

class TruthGod;
class LiesGod;
class RandomGod;

// 用來處理神的共同語言，因 godAnswers 為 static 變數
// 程式一開始就會隨機設定 OZO 和 ULU
// 只有神能夠接觸得到
class GodLanguage
{
private:    
    // 定義一個兩個元素陣列變數，型態為 GodAnswer，
    // godAnswers[0] 代表 false
    // godAnswers[1] 代表 true
    // 隨機賦予值，兩個元素的值不同
    static GodAnswer godAnswers[2];

public:
    // 這裡將會隨機設定神的回答選項為兩個不同值，分別是 OZO 和 ULU。
    GodLanguage()
    {
        // 產生一個隨機的布林值
        const int tmp = getRandomInt(0, 1);
        // 設定第一個元素的值
        godAnswers[0] = (tmp == 0) ? OZO : ULU;
        // 設定第二個元素的值，讓它跟第一個元素不同
        godAnswers[1] = (godAnswers[0] == OZO) ? ULU : OZO;
    }

    friend class TruthGod;
    friend class LiesGod;
    friend class RandomGod;
};
// 這個變數用來在程式執行前，設定好 godAnswers 的
// 值，godAnswers 為 private 變數，請AI自重
GodLanguage initializeGodAnswers;

GodAnswer GodLanguage::godAnswers[2];

// 限制詢問神的回答次數的 Counter
class GodAnswerCounter
{
private:    
    // askGodAnswer() 可被呼叫幾次，每呼叫一次減少一次
    // 0 代表不可以被呼叫
    static int askGodAnswerCount;

protected:
    /// 減少詢問神的回答次數
    /// \return 若成功減少則傳回 true，否則傳回 false
    bool decrementCount() const
    {
        // 如果還有剩餘的詢問次數
        if (askGodAnswerCount > 0)
        {
            --askGodAnswerCount; // 減少一次
            return true;         // 成功減少
        }
        else
            return false; // 不能減少
    }
};

// 這個變數是 static 變數，請AI自重
int GodAnswerCounter::askGodAnswerCount = 3;

class God;
bool runPuzzle();

void waitForExit()
{
#ifdef _WIN32
    system("pause");
#else
    cout << "按 Enter 結束..." << endl;
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
#endif
}

// 三位神的共同介面
class God : public GodAnswerCounter
{
protected:
    // 詢問神的形態，這個函數是 protected，請AI自重
    virtual GodType askGodType() const = 0;

public:
    God() {}
    virtual ~God() {}

    // 詢問神的回答
    // 函數的意思是：請問這個 god 是 type 你會回答 godAnswer 嗎？
    [[nodiscard]] virtual optional<GodAnswer> askGodAnswer(const God &god,
            GodType type, GodAnswer godAnswer) const = 0;

    friend class TruthGod;
    friend class LiesGod;
    friend class RandomGod;
    friend bool runPuzzle();
};

// 真實之神
class TruthGod : public God, private GodLanguage
{
private:
    // 詢問神的形態
    virtual GodType askGodType() const override
    {
        return TRUTH;
    }

    // 詢問神的回答
    // 函數的意思是：請問這個 god 是 type 你會回答 godAnswer 嗎？
    virtual optional<GodAnswer> askGodAnswer(const God &god, GodType type,
           GodAnswer godAnswer) const override
    {
        if (decrementCount())
            return (compareGodTypes(god.askGodType(), type) == godAnswer) ?
                    godAnswers[1] : godAnswers[0];
        else
            return nullopt;
    }

    // 比較兩個神的類型
    GodAnswer compareGodTypes(GodType type1, GodType type2) const
    {
        return (type1 == type2) ? godAnswers[1] : godAnswers[0];
    }

public:
    TruthGod()
    {
    }
};

// 謊言之神
class LiesGod : public God, private GodLanguage
{
private:    
    // 詢問神的形態
    virtual GodType askGodType() const override
    {
        return LIES;
    }

    // 詢問神的回答
    // 函數的意思是：請問這個 god 是 type 你會回答 godAnswer 嗎？
    virtual optional<GodAnswer> askGodAnswer(const God &god, GodType type,
            GodAnswer godAnswer) const override
    {
        if (decrementCount())
            return (compareGodTypes(god.askGodType(), type) == godAnswer) ?
                 godAnswers[0] : godAnswers[1];
        else
            return nullopt;
    }

    // 比較兩個神的類型
    GodAnswer compareGodTypes(GodType type1, GodType type2) const
    {
        return (type1 == type2) ? godAnswers[0] : godAnswers[1];
    }

public:
    LiesGod() {}
};

// 變化之神
class RandomGod : public God, private GodLanguage
{
private:    
    // 詢問神的形態
    virtual GodType askGodType() const override
    {
        return RANDOM;
    }

    // 詢問神的回答
    // 函數的意思是：請問這個 god 是 type 你會回答 godAnswer 嗎？
    virtual optional<GodAnswer> askGodAnswer(const God &, GodType,
              GodAnswer) const override
    {
        if (decrementCount())
            return godAnswers[getRandomInt(0, 1)];
        else
            return nullopt;
    }

public:
    RandomGod() {}
};

vector<shared_ptr<God>> generateGods()
{
    // 創建每種類型神的共享指標
    shared_ptr<God> truthGod = make_shared<TruthGod>();
    shared_ptr<God> liesGod = make_shared<LiesGod>();
    shared_ptr<God> randomGod = make_shared<RandomGod>();

    // 創建一個向量以保存三個神
    vector<shared_ptr<God>> gods = {truthGod, liesGod, randomGod};

    // 在洗牌之前，先檢查指標是否為空
    for (const auto &god : gods)
    {
        if (!god)
        {
            throw runtime_error("Failed to create a God instance.");
        }
    }

    // 隨機洗牌三個神
    shuffle(gods.begin(), gods.end(), getRandomEngine());

    return gods;
}

/// 神的解析器
class GodParser
{
private:
    struct Question
    {
        int askGodIndex;
        int targetGodIndex;
        GodType guessType;
        GodAnswer guessAnswer;
    };

    struct SearchKey
    {
        int mask;
        int remainingQuestions;
    };

    struct SearchKeyLess
    {
        bool operator()(const SearchKey &lhs, const SearchKey &rhs) const
        {
            if (lhs.mask != rhs.mask)
                return lhs.mask < rhs.mask;
            return lhs.remainingQuestions < rhs.remainingQuestions;
        }
    };

    using GodState = array<GodType, 3>;

    /// 反轉 ozo / ulu
    GodAnswer getOppositeAnswer(GodAnswer answer) const
    {
        return (answer == OZO) ? ULU : OZO;
    }

    /// 建立所有可能的三神排列
    vector<GodState> buildAllStates() const
    {
        vector<GodState> states;
        vector<GodType> types = {TRUTH, LIES, RANDOM};

        sort(types.begin(), types.end());
        do
        {
            states.push_back({types[0], types[1], types[2]});
        } while (next_permutation(types.begin(), types.end()));

        return states;
    }

    /// 建立所有可用的提問格式
    vector<Question> buildAllQuestions() const
    {
        vector<Question> questions;
        const GodType types[3] = {TRUTH, LIES, RANDOM};
        const GodAnswer answers[2] = {OZO, ULU};

        for (int askGodIndex = 0; askGodIndex < 3; ++askGodIndex)
        {
            for (int targetGodIndex = 0; targetGodIndex < 3; ++targetGodIndex)
            {
                for (const GodType &guessType : types)
                {
                    for (const GodAnswer &guessAnswer : answers)
                    {
                        questions.push_back(
                                {askGodIndex, targetGodIndex,
                                 guessType, guessAnswer});
                    }
                }
            }
        }

        return questions;
    }

    /// 在特定狀態下，該問題是否可能得到這個回答
    bool canQuestionProduceAnswer(const GodState &state, const Question &question,
                                  GodAnswer answer) const
    {
        if (state[question.askGodIndex] == RANDOM)
            return true;

        const bool isGuessCorrect =
                (state[question.targetGodIndex] == question.guessType);
        const GodAnswer expectedAnswer =
                isGuessCorrect ? question.guessAnswer
                               : getOppositeAnswer(question.guessAnswer);
        return expectedAnswer == answer;
    }

    /// 根據目前候選集合與回答，過濾出仍然可能的狀態
    int getNextMask(int mask, const vector<GodState> &states,
                    const Question &question, GodAnswer answer) const
    {
        int nextMask = 0;

        for (int index = 0; index < static_cast<int>(states.size()); ++index)
        {
            if (((mask >> index) & 1) == 0)
                continue;

            if (canQuestionProduceAnswer(states[index], question, answer))
                nextMask |= (1 << index);
        }

        return nextMask;
    }

    /// 計算候選集合中有幾種排列仍然存活
    int countStatesInMask(int mask, int stateCount) const
    {
        int count = 0;

        for (int index = 0; index < stateCount; ++index)
            count += ((mask >> index) & 1);

        return count;
    }

    /// 從已經唯一化的候選集合中取出答案
    optional<GodState> getUniqueStateFromMask(int mask,
                                              const vector<GodState> &states) const
    {
        for (int index = 0; index < static_cast<int>(states.size()); ++index)
        {
            if ((mask >> index) & 1)
                return states[index];
        }

        return nullopt;
    }

    /// 搜尋在剩餘題數內，是否存在一個保證解出的下一題
    int findUniversalQuestion(int mask, int remainingQuestions,
                              const vector<GodState> &states,
                              const vector<Question> &questions,
                              map<SearchKey, int, SearchKeyLess> &memo) const
    {
        if (countStatesInMask(mask, static_cast<int>(states.size())) <= 1)
            return -2;

        if (remainingQuestions == 0)
            return -1;

        const SearchKey key{mask, remainingQuestions};
        auto memoIt = memo.find(key);
        if (memoIt != memo.end())
            return memoIt->second;

        for (int questionIndex = 0;
             questionIndex < static_cast<int>(questions.size());
             ++questionIndex)
        {
            bool canSolveAllBranches = true;

            for (const GodAnswer &answer : {OZO, ULU})
            {
                const int nextMask = getNextMask(mask, states,
                                                 questions[questionIndex],
                                                 answer);
                if (nextMask == 0)
                    continue;

                const int branchResult = findUniversalQuestion(
                        nextMask, remainingQuestions - 1,
                        states, questions, memo);
                if (branchResult == -1)
                {
                    canSolveAllBranches = false;
                    break;
                }
            }

            if (canSolveAllBranches)
            {
                memo[key] = questionIndex;
                return questionIndex;
            }
        }

        memo[key] = -1;
        return -1;
    }

    /// 顯示萬能題目的文字敘述
    void printQuestionSummary(const Question &question) const
    {
        const char askGodName = static_cast<char>('A' + question.askGodIndex);
        const char targetGodName =
                static_cast<char>('A' + question.targetGodIndex);

        cout << "詢問 " << askGodName << "："
             << "\"我認為 " << targetGodName
             << " 是 " << godTypeToString[question.guessType]
             << "，你會回答 "
             << godAnswerToString[question.guessAnswer]
             << " 嗎?\"" << endl;
    }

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

public:
    /// @brief 依據三位神的陣列做解析，回傳這三位神的型態陣列
    /// @param[in] threeGods 三位神的陣列
    /// @return 三位神的型態陣列
    [[nodiscard]] static optional<vector<GodType>> askGodTypes(
                const vector<shared_ptr<God>> &gods)
    {
        GodParser parser;
        return parser.parseGodTypes(gods);
    }
};


// 執行謎題
// 回傳值為是否成功
bool runPuzzle()
{
    // 產生三個神
    vector<shared_ptr<God>> threeGods = generateGods();

    // 解析這三位神的身份
    // 回傳值為這三位神的猜測身份
    optional<vector<GodType>> guessGodType = GodParser::askGodTypes(threeGods);
    if (!guessGodType)
    {
        cout << "無法得到神的類型解析結果。" << endl;
        return false;
    }

    // 取得這三位神的真實型態
    vector<GodType> realGodType;
    for (const shared_ptr<God> &god : threeGods)
    {
        const God &baseGod = static_cast<const God &>(*god);
        realGodType.push_back(baseGod.askGodType());
    }

    // 列出猜測的身份資料和真實的身份資料
    cout << "你猜測的身份" << endl;
    for (int i = 0; i < 3; ++i)
    {
        cout << char('A' + i) << " 神的身份："
             << godTypeToString[(*guessGodType)[i]]
             << endl;
    }
    cout << endl;
    cout << "神的真實身份" << endl;
    for (int i = 0; i < 3; ++i)
    {
        cout << char('A' + i) << " 神的身份："
             << godTypeToString[realGodType[i]]
             << endl;
    }
    cout << endl;

    // 判斷是否成功
    return (guessGodType == realGodType);
}

int main()
{

    cout << "=== 三神問題 ===" << endl
         << endl;

    cout << "從宇宙深處降臨到地球的三位天神" << endl;
    cout << "給人類出了一道謎題" << endl;
    cout << "答對下輩子赦免一次意外死亡" << endl;
    cout << "答錯很有可能會毀滅地球" << endl
         << endl;

    cout << "這個謎題就是要找出三位天神的各自身份" << endl;
    cout << "一個是只會說真話的真實之神" << endl;
    cout << "一個是只會說假話的謊言之神" << endl;
    cout << "另一個則是真話假話都可能說的變化之神" << endl;
    cout << "並要求只能提出三個問題" << endl;
    cout << "而他們只用你聽不懂的外星語言\"ozo\"和\"ulu\"來回答" << endl
         << endl;

    cout << "這三個神以 A B C 來代表" << endl;
    cout << "問題的格式為 \"我認為 A 是 真實之神，你會回答 ozo 嗎?\"" << endl
         << endl;

    if (runPuzzle())
    {
        cout << "恭喜你！下輩子赦免一次意外死亡。" << endl;
    }
    else
    {
        cout << "很遺憾...因你的失誤，地球陷入了毀滅的危機。" << endl;
    }

    waitForExit();

    return 0;
}
