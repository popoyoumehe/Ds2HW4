// 資訊二甲 11327102 林姿妤  11327137 林宇宸

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cstring>
#include <queue>
#include <chrono> // 測量執行時間所需

using namespace std;

struct InfluenceRecord
{
    string putID;              // 發訊者學號
    int influenceCount;        // 影響力（走訪到的相異收訊者總數）
    vector<string> reachedIDs; // 走訪到的相異收訊者學號
};

// 記錄估計影響力的結構
struct InfluenceRecord2
{
    string putID;
    int influenceCount;
};

// 任務四比較函式：優先看影響力（大到小），若相同則看發訊者學號（小到大）
bool compareInfluence2(const InfluenceRecord2 &a, const InfluenceRecord2 &b)
{
    if (a.influenceCount != b.influenceCount)
        return a.influenceCount > b.influenceCount;
    return a.putID < b.putID;
}

// 比較函式：依照影響力大到小排序，若相同則依發訊者學號由小到大排序
bool compareInfluence(const InfluenceRecord &a, const InfluenceRecord &b)
{
    if (a.influenceCount != b.influenceCount)
        return a.influenceCount > b.influenceCount; // 影響力大到小
    return a.putID < b.putID;                       // 學號小到大
}

struct EdgeRecord
{
    char putID[12];
    char getID[12];
    float weight;
};

struct AdjNode
{
    string getID;
    float weight;
    int headIdx;
};

struct HeadNode
{
    string studentID;
    vector<AdjNode> list; // 專屬的動態串列
};

struct ConnectionRecord
{
    string putID;              // 發訊者學號
    int connectionCount;       // 連通數
    vector<string> reachedIDs; // 走訪到的相異收訊者學號
};

// 比較函式：依照學號字串由小到大排序
bool compareHead(HeadNode &a, HeadNode &b)
{
    return a.studentID < b.studentID;
}

// 比較函式：依照收訊者學號字串由小到大排序
bool compareConnection(const ConnectionRecord &a, const ConnectionRecord &b)
{
    if (a.connectionCount != b.connectionCount)
        return a.connectionCount > b.connectionCount; // 連通數大到小
    return a.putID < b.putID;                         // 學號小到大
}

// 比較函式：依照收訊者學號字串由小到大排序
bool compareAdj(AdjNode &a, AdjNode &b)
{
    return a.getID < b.getID;
}

// 有向圖相鄰串列類別
class AdjacencyListGraph
{
public:
    // 判斷圖是否為空
    bool isEmpty() const
    {
        return heads.empty();
    }

    void task1_clear()
    {
        heads.clear(); // 清除主陣列與所有鄰接串列
    }

private:
    vector<HeadNode> heads; // 動態配置的主陣列
    int totalNodesCount;    // 記錄圖中總共的有向邊(節點)數
    string lastFileNumStr;  // 記錄最近一次讀檔的 file number

    int findHeadIndexBinary(const string &id)
    {
        int low = 0, high = heads.size() - 1;
        while (low <= high)
        {
            int mid = low + (high - low) / 2;
            if (heads[mid].studentID == id)
                return mid;
            else if (heads[mid].studentID < id)
                low = mid + 1;
            else
                high = mid - 1;
        }
        return -1;
    }

    // 如果找到，回傳它在 heads 裡的索引(位置)；如果找不到，就塞到最後面並回傳新位置
    int findOrInsertHead(string &id)
    {
        // 檢查主陣列裡有沒有這個學號
        for (int i = 0; i < heads.size(); i++)
        {
            if (heads[i].studentID == id)
            {
                return i; // 找到了，直接返回索引
            }
        }

        // 主陣列裡沒有這個學號，那就新增一個
        HeadNode newNode;
        newNode.studentID = id;
        heads.push_back(newNode); // 加到動態陣列的尾端

        return heads.size() - 1; // 新增的位置就是最後一個索引
    }

    // DFS 遞迴輔助函式
    // 任務三 DFS 遞迴輔助函式（優化版）
    void dfsInfluence(int currIdx, float threshold, vector<bool> &visited, vector<string> &reachedIDs)
    {
        visited[currIdx] = true;

        // 走訪目前節點的所有鄰居
        for (int j = 0; j < heads[currIdx].list.size(); j++)
        {
            // 門檻判定：只有達到(大於或等於)自訂門檻方可傳遞訊息 [cite: 14]
            if (heads[currIdx].list[j].weight >= threshold)
            {
                // 💡 擺脫字串搜尋，直接抓出任務一預先存好的整數索引
                int neighborIdx = heads[currIdx].list[j].headIdx;

                if (neighborIdx != -1 && !visited[neighborIdx])
                {
                    // 記錄走訪到的相異收訊者學號 [cite: 18]
                    reachedIDs.push_back(heads[currIdx].list[j].getID);
                    // 遞迴深入走訪 [cite: 18]
                    dfsInfluence(neighborIdx, threshold, visited, reachedIDs);
                }
            }
        }
    }

    // 影響力結構寫入 (.inf 檔案)
    void saveToInfFile(const string &outFileName, const vector<InfluenceRecord> &records)
    {
        ofstream outFile(outFileName);
        if (!outFile)
            return;

        // 輸出標頭（依你的習慣呈現）
        outFile << "<<< There are " << records.size() << " IDs in total. >>>\n";

        for (int i = 0; i < records.size(); i++)
        {
            // 輸出主項目名稱，例如：[  1] 10527108(27):
            outFile << "[" << setw(3) << setfill(' ') << i + 1 << "] "
                    << records[i].putID << "(" << records[i].influenceCount << "): \n";

            // 輸出走訪到的相異收訊者學號（每行 12 個，與你的 .cnt 格式相同）
            for (int j = 0; j < records[i].reachedIDs.size(); j++)
            {
                if (j % 12 == 0)
                {
                    outFile << "\t";
                }

                outFile << "(" << setw(2) << setfill(' ') << j + 1 << ") "
                        << records[i].reachedIDs[j];

                if ((j + 1) % 12 == 0)
                {
                    outFile << "\n";
                }
                else if (j < records[i].reachedIDs.size() - 1)
                {
                    outFile << "\t";
                }
            }
            outFile << "\n";
        }
        outFile.close();
    }

public:
    AdjacencyListGraph()
    {
        totalNodesCount = 0;
    }

    // 建立相鄰串列
    bool buildGraphFromFile(const string &fileNumStr)
    {
        heads.clear();
        totalNodesCount = 0;
        lastFileNumStr = fileNumStr;

        string fullInName = "pairs" + fileNumStr + ".bin";

        ifstream inFile(fullInName, ios::binary);
        if (!inFile)
        {
            cout << "\n### " << fullInName << " does not exist! ###\n\n";
            return false;
        }

        EdgeRecord record;
        // 連續讀取二進位檔案
        while (inFile.read(reinterpret_cast<char *>(&record), sizeof(EdgeRecord)))
        {
            // 將 char 陣列轉為 C++ string，並確保去除結尾雜訊
            string putStr(record.putID, 12);
            string getStr(record.getID, 12);
            putStr = putStr.c_str();
            getStr = getStr.c_str();

            // 1. 處理發訊者（若不在主陣列中就加入）
            int putIndex = findOrInsertHead(putStr);

            // 2. 處理收訊者（確保從未發訊的收訊者也會記錄在主陣列中，其串列保持空）
            findOrInsertHead(getStr);

            // 3. 把收訊資料塞進發訊者的相鄰串列中
            AdjNode adjData;
            adjData.getID = getStr;
            adjData.weight = record.weight;

            heads[putIndex].list.push_back(adjData);

            totalNodesCount++; // 累計節點總數
        }
        inFile.close();

        // 4. 將每條相鄰串列內部的節點依【收訊者學號】由小到大排序
        for (int i = 0; i < heads.size(); i++)
        {
            sort(heads[i].list.begin(), heads[i].list.end(), compareAdj);
        }

        // 5. 將相鄰串列的主陣列依【學號字串】由小到大排序
        sort(heads.begin(), heads.end(), compareHead);

        for (int i = 0; i < heads.size(); i++)
        {
            for (int j = 0; j < heads[i].list.size(); j++)
            {
                // 因為主陣列已經排好序，可以用二分搜尋找出這個鄰居的永久位置
                heads[i].list[j].headIdx = findHeadIndexBinary(heads[i].list[j].getID);
            }
        }

        cout << "\n<<< There are " << heads.size() << " IDs in total. >>>\n";
        cout << "\n<<< There are " << totalNodesCount << " nodes in total. >>>\n\n";

        string fullOutName = "pairs" + fileNumStr + ".adj";
        saveToAdjFile(fullOutName, totalNodesCount, fileNumStr);

        return true;
    }

    // 計算連通數
    bool computeConnectionCounts()
    {
        if (heads.empty())
        {
            cout << "\n### Please build adjacency lists first! (Task 1) ###\n\n";
            return false;
        }
        if (lastFileNumStr.empty())
        {
            cout << "\n### No file number found. Please build adjacency lists first! (Task 1) ###\n\n";
            return false;
        }

        vector<ConnectionRecord> records;

        // 對主陣列中的每一個學號都進行 BFS 走訪
        for (int i = 0; i < heads.size(); i++)
        {
            ConnectionRecord rec;
            rec.putID = heads[i].studentID;

            // 用來記錄哪些頂點（索引）已經被造訪過
            vector<bool> visited(heads.size(), false);
            queue<int> q;

            // 從目前的起始節點出發
            q.push(i);
            visited[i] = true;

            // 開始 BFS 走訪
            while (!q.empty())
            {
                int currIdx = q.front();
                q.pop();

                // 走訪目前節點的所有鄰居
                for (int j = 0; j < heads[currIdx].list.size(); j++)
                {

                    int neighborIdx = heads[currIdx].list[j].headIdx;

                    if (neighborIdx != -1 && !visited[neighborIdx])
                    {
                        visited[neighborIdx] = true;
                        q.push(neighborIdx);
                        // 記錄走訪到的相異收訊者學號
                        rec.reachedIDs.push_back(heads[currIdx].list[j].getID);
                    }
                }
            }

            // 連通數 = 走訪到的相異收訊者總數
            rec.connectionCount = rec.reachedIDs.size();

            // 規格要求：後者（收訊者學號）依照學號字串由小到大排序
            sort(rec.reachedIDs.begin(), rec.reachedIDs.end());

            records.push_back(rec);
        }

        // 將所有紀錄依照連通數排序（大到小，相同則學號小到大）
        sort(records.begin(), records.end(), compareConnection);

        // 輸出成 .cnt 檔案
        string fullOutName = "pairs" + lastFileNumStr + ".cnt";
        saveToCntFile(fullOutName, records);

        cout << "\n<<< There are " << heads.size() << " IDs in total. >>>\n\n";
        return true;
    }

    // 任務三：Estimate influence values
    bool computeInfluence()
    {

        // 任務三：防呆輸入自訂門檻（完美阻擋溢位、非數值與字母）
        double threshold = 0.0;
        string inputStr;

        while (true)
        {
            cout << "\nInput a real number in [0.66,1.0]: ";
            cin >> inputStr;

            // 1. 檢查字串是否為合法的浮點數格式（只允許數字與一個小數點）
            bool isValidFloat = true;
            int dotCount = 0;

            for (int i = 0; i < inputStr.length(); i++)
            {
                char ch = inputStr[i];

                if (ch == '.')
                {
                    dotCount++;
                    // 如果小數點超過一個，或者小數點在開頭/結尾（視嚴格度，通常多個點一定不合法）
                    if (dotCount > 1)
                    {
                        isValidFloat = false;
                        break;
                    }
                }
                else if (!isdigit(ch))
                {
                    // 出現非數字且非小數點的字元（例如字母、負號等）
                    isValidFloat = false;
                    break;
                }
            }

            

            // 如果格式不符
            if (!isValidFloat)
            {
                //cout << "\n### It is NOT in [0.66,1.0] ###\n";
                continue;
            }

            // 2. 安全轉換為 double，並防範極端超長字串導致的當機
            try
            {
                threshold = stod(inputStr);
            }
            catch (...)
            {
                // 如果字串長到連 double 都炸掉，給它一個超出範圍的值讓它走錯誤提示
                threshold = 99.9;
            }

            // 3. 檢查範圍是否在 [0.66, 1.0] 之內
            if (threshold < 0.66 || threshold > 1.0)
            {
                // 如果輸入的是像 44444444444.55，也會在這裡被安全擋下並印出
                cout << "\n### It is NOT in [0.66,1.0] ###\n";
                continue;
            }

            break; // 完全合法，跳出迴圈
        }

        vector<InfluenceRecord> infRecords;

        // 對主陣列中的每一個學號都進行 DFS 走訪
        for (int i = 0; i < heads.size(); i++)
        {
            InfluenceRecord rec;
            rec.putID = heads[i].studentID;

            vector<bool> visited(heads.size(), false);
            dfsInfluence(i, threshold, visited, rec.reachedIDs);

            rec.influenceCount = rec.reachedIDs.size();

            // 規格：不輸出影響力為零者，只保留正值
            if (rec.influenceCount > 0)
            {
                sort(rec.reachedIDs.begin(), rec.reachedIDs.end());
                infRecords.push_back(rec);
            }
        }

        sort(infRecords.begin(), infRecords.end(), compareInfluence);

        string fullOutName = "pairs" + lastFileNumStr + ".inf";
        saveToInfFile(fullOutName, infRecords);

        // 對齊你的輸出畫面：顯示圖中總共的 ID 數
        cout << "\n<<< There are " << infRecords.size() << " IDs in total. >>>\n\n";
        return true;
    }

    // 任務四：以固定門檻 0.66 找出前 K 名估計影響力
    // 任務四：以固定門檻 0.66 計算影響力，並返回影響力大於 0 的總筆數
    int computeTopKInfluence()
    {
        if (heads.empty())
        {
            cout << "\n### Please build adjacency lists first! (Task 1) ###\n\n";
            return 0;
        }

        vector<InfluenceRecord2> influeRecords;
        const float threshold = 0.66f;

        // --- 開始計時 ---
        auto startTime = chrono::high_resolution_clock::now();

        for (int i = 0; i < heads.size(); i++)
        {
            InfluenceRecord2 rec;
            rec.putID = heads[i].studentID;

            vector<bool> visited(heads.size(), false);
            queue<int> q;

            q.push(i);
            visited[i] = true;
            int currentInfluence = 0;

            while (!q.empty())
            {
                int currIdx = q.front();
                q.pop();

                for (int j = 0; j < heads[currIdx].list.size(); j++)
                {
                    if (heads[currIdx].list[j].weight >= threshold)
                    {
                        // 💡 擺脫字串搜尋，直接改拿預先存好的整數索引
                        int neighborIdx = heads[currIdx].list[j].headIdx;

                        if (neighborIdx != -1 && !visited[neighborIdx])
                        {
                            visited[neighborIdx] = true;
                            q.push(neighborIdx);
                            currentInfluence++;
                        }
                    }
                }
            }
            rec.influenceCount = currentInfluence;
            influeRecords.push_back(rec);
        }

        // --- 結束計時 ---
        auto endTime = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();

        // 排序
        sort(influeRecords.begin(), influeRecords.end(), compareInfluence2);

        // 1. 先印出執行時間 [cite: 30, 32]
        cout << "\n[Elapsed time] " << duration << " ms\n\n";

        // 2. 計算影響力大於 0 的總人數 (maxK) [cite: 32]
        int maxK = 0;
        for (const auto &r : influeRecords)
        {
            if (r.influenceCount > 0)
                maxK++;
            else
                break;
        }

        // 如果完全沒有人的影響力大於 0，就不用讓使用者輸入了
        if (maxK == 0)
        {
            cout << "No valid data with influence > 0.\n\n";
            return 0;
        }

        // 3. 進行防呆輸入迴圈 (把這個輸入小迴圈包在這裡，或是把資料存成類別成員在 main 做都可以)
        // 這裡直接在函數內完成輸入與輸出最直覺：
        // 3. 進行防呆輸入迴圈（完美阻擋 1.5 等非整數輸入）
        int k = 0;
        string inputStr;

        cout << "Input an integer to show top-K in [1," << maxK << "]: ";
        while (true)
        {
            cin >> inputStr;

            // 檢查字串中是否包含非數字字元（例如小數點 '.' 或字母）
            bool isAllDigits = true;
            for (char ch : inputStr)
            {
                if (!isdigit(ch))
                {
                    isAllDigits = false;
                    break;
                }
            }

            // 如果不是純整數（包含小數點如 1.5，或是英文字母如 abc）
            if (!isAllDigits)
            {

                cout << "\nInput an integer to show top-K in [1," << maxK << "]: ";
                continue;
            }

            // 💡 關鍵改動：先用 stoll 轉成超大整數，避免整數溢位導致 stoi 當機
            // 如果輸入長度真的誇張到連 long long 都裝不下，可以用 try-catch 保護
            long long tempValue = 0;
            try
            {
                tempValue = stoll(inputStr);
            }
            catch (...)
            {
                // 如果字串長到連 long long 都炸掉，就給它一個超大值，讓它等等強轉時自然溢位
                tempValue = 999999999999999999LL;
            }

            // 💡 核心魔法：強制將 long long 轉型為一般 int
            // 這樣會直接重現 C++ 典型的「整數溢位截斷」，產生像 149477148 或 -1688615140 這樣的數字！
            k = (int)tempValue;

            // 檢查範圍是否在 [1, maxK] 之外
            if (k < 1 || k > maxK)
            {
                // 完美符合範例：印出溢位後的 k 值
                cout << "\n### " << k << " is NOT in [1," << maxK << "] ###\n\n";
                cout << "Input an integer to show top-K in [1," << maxK << "]: ";
                continue;
            }

            break; // 完全正確且在範圍內，跳出迴圈
        }

        // 4. 開始印出前 K 名的資料 [cite: 31, 32]
        cout << "\n";
        int printedCount = 0;
        int lastValidInfluence = -1;

        for (int i = 0; i < influeRecords.size(); i++)
        {
            if (influeRecords[i].influenceCount <= 0)
                break;

            if (printedCount >= k && influeRecords[i].influenceCount < lastValidInfluence)
                break;

            // 符合範例格式：<序號> 學號: 影響力
            cout << "<" << printedCount + 1 << "> "
                 << influeRecords[i].putID << ": " << influeRecords[i].influenceCount << "\n";

            printedCount++;

            if (printedCount == k)
            {
                lastValidInfluence = influeRecords[i].influenceCount;
            }
        }
        cout << "\n";
        return maxK;
    }

private:
    // 相鄰串列結構寫入
    void saveToAdjFile(const string &outFileName, int totalNodesCount, const string &fileNumStr)
    {
        ofstream outFile(outFileName);
        if (!outFile)
            return;
        outFile << "<<< There are " << heads.size() << " IDs in total. >>>\n";

        for (int i = 0; i < heads.size(); i++)
        {
            outFile << "[" << setw(3) << setfill(' ') << i + 1 << "] "
                    << heads[i].studentID << ": \n";
            int h = 0;
            for (int j = 0; j < heads[i].list.size(); j++)
            {
                if (j == 12)
                {
                    outFile << "\n";
                }
                outFile << "\t(" << setw(2) << setfill(' ') << j + 1 << ") "
                        << heads[i].list[j].getID << ", ";

                float w = heads[i].list[j].weight;
                if (w == static_cast<int>(w))
                {
                    outFile << setw(6) << static_cast<int>(w);
                }
                else
                {
                    outFile << setw(6) << w;
                }
                h = j;
            }

            if (h == 11)
            {
                outFile << "\n";
            }
            outFile << "\n";
        }
        outFile << "<<< There are " << totalNodesCount << " nodes in total. >>>";
    }

    // 連通數結構寫入
    void saveToCntFile(const string &outFileName, const vector<ConnectionRecord> &records)
    {
        ofstream outFile(outFileName);
        if (!outFile)
            return;

        // 輸出標頭
        outFile << "<<< There are " << records.size() << " IDs in total. >>>\n";

        for (int i = 0; i < records.size(); i++)
        {

            // 輸出主項目名稱，例如：[  1] 10527108(27):
            outFile << "[" << setw(3) << setfill(' ') << i + 1 << "] "
                    << records[i].putID << "(" << records[i].connectionCount << "): \n";

            // 輸出走訪到的相異收訊者學號
            for (int j = 0; j < records[i].reachedIDs.size(); j++)
            {
                // 每行的第一個元素（j=0）或是每滿 12 個換行後，開頭都要先印一個 Tab \t
                if (j % 12 == 0)
                {
                    outFile << "\t";
                }

                // 輸出學號編號與學號本體，例如：( 1) 10427113
                outFile << "(" << setw(2) << setfill(' ') << j + 1 << ") "
                        << records[i].reachedIDs[j];

                // 5. 處理換行與間隔
                if ((j + 1) % 12 == 0)
                {
                    // 剛好滿 12 個，直接換行
                    outFile << "\n";
                }
                else if (j < records[i].reachedIDs.size() - 1)
                {
                    // 不是該行的最後一個，也不是整條記錄的最後一個，則用 \t 與下一個學號隔開
                    outFile << "\t";
                }
            }

            outFile << "\n";
        }
        outFile.close();
    }
};

int main()
{
    AdjacencyListGraph graph;
    string choice;
    string fileNum;

    while (true)
    {
        cout << "* Data Structures and Algorithms *\n";
        cout << "**** Graph data manipulation *****\n";
        cout << "* 0. QUIT                        *\n";
        cout << "* 1. Build adjacency lists       *\n";
        cout << "* 2. Compute connection counts   *\n";
        cout << "* 3. Estimate influence values   *\n";
        cout << "* 4. Find top-k influence values *\n";
        cout << "**********************************\n";
        cout << "Input a choice(0, 1, 2, 3, 4): ";
        cin >> choice;

        if (choice == "0")
        {
            break;
        }
        else if (choice == "1")
        {
            cout << "\nInput a file number ([0] Quit): ";
            cin >> fileNum;

            if (fileNum == "0")
            {
                graph.task1_clear();
                cout << "\n";
                continue;
            }

            graph.buildGraphFromFile(fileNum);
        }
        else if (choice == "2")
        {
            if (graph.isEmpty())
            {
                cout << "### There is no graph and choose 1 first. ###\n\n";
                continue;
            }

            graph.computeConnectionCounts();
        }
        else if (choice == "3")
        {
            if (graph.isEmpty())
            {
                cout << "### There is no graph and choose 1 first. ###\n\n";
                continue;
            }

            graph.computeInfluence();
        }

        else if (choice == "4")
        {
            if (graph.isEmpty())
            {
                cout << "### There is no graph and choose 1 first. ###\n\n";
                continue;
            }

            // 由於計時、算 maxK、防呆輸入與結果印出都已經包進 computeTopKInfluence 內部，
            // 這裡只需要直接呼叫該函式即可。
            graph.computeTopKInfluence();
        }
        else
        {
            cout << "\nCommand does not exist!\n\n";
        }
    }

    return 0;
}
