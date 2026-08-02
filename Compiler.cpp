#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
using namespace std;

// Shared helper functions
string trim(const string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool isIdentifierTok(const string &s)
{
    if (s.empty() || !(isalpha(s[0]) || s[0] == '_'))
        return false;
    for (char c : s)
        if (!isalnum(c) && c != '_')
            return false;
    return true;
}

bool isNumberTok(const string &s)
{
    if (s.empty())
        return false;
    for (char c : s)
        if (!isdigit(c) && c != '.')
            return false;
    return true;
}

vector<string> tokenizeExpr(const string &expr)
{
    vector<string> toks;
    string cur;
    for (size_t i = 0; i < expr.size(); i++)
    {
        char c = expr[i];
        if (isspace(c))
        {
            if (!cur.empty())
            {
                toks.push_back(cur);
                cur.clear();
            }
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')')
        {
            if (!cur.empty())
            {
                toks.push_back(cur);
                cur.clear();
            }
            toks.push_back(string(1, c));
        }
        else
        {
            cur += c;
        }
    }
    if (!cur.empty())
        toks.push_back(cur);
    return toks;
}

// STAGE 1 : Comment Remover + Tokenizer
string removeComments(const string &code)
{
    string result;
    enum State
    {
        NORMAL,
        IN_STRING,
        IN_CHAR,
        IN_SL_COMMENT,
        IN_ML_COMMENT
    };
    State state = NORMAL;

    for (size_t i = 0; i < code.size(); i++)
    {
        char c = code[i];
        char next = (i + 1 < code.size()) ? code[i + 1] : '\0';

        if (state == NORMAL)
        {
            if (c == '/' && next == '/')
            {
                state = IN_SL_COMMENT;
                i++;
            }
            else if (c == '/' && next == '*')
            {
                state = IN_ML_COMMENT;
                i++;
            }
            else if (c == '"')
            {
                state = IN_STRING;
                result += c;
            }
            else if (c == '\'')
            {
                state = IN_CHAR;
                result += c;
            }
            else
                result += c;
        }
        else if (state == IN_STRING)
        {
            result += c;
            if (c == '\\' && i + 1 < code.size())
                result += code[++i];
            else if (c == '"')
                state = NORMAL;
        }
        else if (state == IN_CHAR)
        {
            result += c;
            if (c == '\\' && i + 1 < code.size())
                result += code[++i];
            else if (c == '\'')
                state = NORMAL;
        }
        else if (state == IN_SL_COMMENT)
        {
            if (c == '\n')
            {
                result += c;
                state = NORMAL;
            }
        }
        else if (state == IN_ML_COMMENT)
        {
            if (c == '*' && next == '/')
            {
                state = NORMAL;
                i++;
            }
        }
    }
    return result;
}

// returns statements as "lhs = rhs", and prints the Stage 1 demo output
vector<string> stage1_run()
{
    ifstream fin("input.c");
    if (!fin.is_open())
    {
        cout << "Error: input.c not found!" << endl;
        exit(1);
    }
    stringstream buffer;
    buffer << fin.rdbuf();
    string rawCode = buffer.str();
    fin.close();

    string cleanCode = removeComments(rawCode);

    vector<string> statements;
    vector<string> typeKeywords = {"int", "float", "char", "double"};

    stringstream ss(cleanCode);
    string line;
    while (getline(ss, line))
    {
        string t = trim(line);
        if (t.empty())
            continue;
        if (t[0] == '#')
            continue;
        if (t == "{" || t == "}")
            continue;
        if (t.find("main(") != string::npos)
            continue;
        if (t.rfind("return", 0) == 0)
            continue;
        if (t.back() != ';')
            continue;
        t.pop_back();
        t = trim(t);
        if (t.empty())
            continue;

        for (auto &kw : typeKeywords)
        {
            if (t.rfind(kw + " ", 0) == 0)
            {
                t = trim(t.substr(kw.size()));
                break;
            }
        }

        vector<string> parts;
        string cur;
        for (char c : t)
        {
            if (c == ',')
            {
                parts.push_back(cur);
                cur.clear();
            }
            else
                cur += c;
        }
        parts.push_back(cur);

        for (auto &p : parts)
        {
            string piece = trim(p);
            if (piece.empty())
                continue;
            size_t eq = piece.find('=');
            if (eq == string::npos)
                continue;
            string lhs = trim(piece.substr(0, eq));
            string rhs = trim(piece.substr(eq + 1));
            if (!isIdentifierTok(lhs))
                continue;
            statements.push_back(lhs + " = " + rhs);
        }
    }

    // build id1, id2, id3 ... mapping and print demonstration output
    map<string, string> idMap;
    int idCounter = 0;
    vector<string> demoLines;

    for (auto &stmt : statements)
    {
        size_t eq = stmt.find('=');
        string lhs = trim(stmt.substr(0, eq));
        string rhs = trim(stmt.substr(eq + 1));

        if (idMap.find(lhs) == idMap.end())
        {
            idCounter++;
            idMap[lhs] = "id" + to_string(idCounter);
        }

        vector<string> rhsTokens = tokenizeExpr(rhs);
        string demoRhs;
        for (auto &tok : rhsTokens)
        {
            if (isIdentifierTok(tok))
            {
                if (idMap.find(tok) == idMap.end())
                {
                    idCounter++;
                    idMap[tok] = "id" + to_string(idCounter);
                }
                demoRhs += idMap[tok];
            }
            else
            {
                demoRhs += tok;
            }
            demoRhs += " ";
        }
        demoRhs = trim(demoRhs);
        demoLines.push_back(idMap[lhs] + " = " + demoRhs);
    }

    cout << "Step-1: Comment Remover + Tokenizer Output :" << endl;
    for (size_t i = 0; i < demoLines.size(); i++)
    {
        cout << demoLines[i];
        if (i != demoLines.size() - 1)
            cout << " , ";
    }
    cout << endl
         << endl;

    return statements;
}

vector<string> g_tokens;
int g_pos;

string lookahead() { return (g_pos < (int)g_tokens.size()) ? g_tokens[g_pos] : "$"; }
void advanceTok() { g_pos++; }

bool parseE();

bool parseF()
{
    string t = lookahead();
    if (t == "(")
    {
        advanceTok();
        if (!parseE())
            return false;
        if (lookahead() != ")")
            return false;
        advanceTok();
        return true;
    }
    else if (isIdentifierTok(t) || isNumberTok(t))
    {
        advanceTok();
        return true;
    }
    return false;
}

bool parseTPrime()
{
    while (lookahead() == "*" || lookahead() == "/")
    {
        advanceTok();
        if (!parseF())
            return false;
    }
    return true;
}

bool parseT()
{
    if (!parseF())
        return false;
    return parseTPrime();
}

bool parseEPrime()
{
    while (lookahead() == "+" || lookahead() == "-")
    {
        advanceTok();
        if (!parseT())
            return false;
    }
    return true;
}

bool parseE()
{
    if (!parseT())
        return false;
    return parseEPrime();
}

bool stage2_run(const vector<string> &statements)
{
    bool allOk = true;
    for (auto &stmt : statements)
    {
        size_t eq = stmt.find('=');
        string lhs = trim(stmt.substr(0, eq));
        string rhs = trim(stmt.substr(eq + 1));

        if (!isIdentifierTok(lhs))
        {
            allOk = false;
            break;
        }

        g_tokens = tokenizeExpr(rhs);
        g_pos = 0;
        bool ok = parseE() && g_pos == (int)g_tokens.size();
        if (!ok)
        {
            allOk = false;
            break;
        }
    }

    cout << "Step-2: Left Recursion Removal + Predictive Parser Output :" << endl;
    cout << endl;
    cout << (allOk ? "( Accepted )" : "( Syntax Error )") << endl
         << endl;
    return allOk;
}

// STAGE 3 : Three Address Code + Assembly Code Generation
int g_tempCount = 0;

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

string generateTAC(const vector<string> &toks, vector<string> &tacLines)
{
    vector<string> operandStack;
    vector<char> operatorStack;

    auto applyOp = [&]()
    {
        string b = operandStack.back();
        operandStack.pop_back();
        string a = operandStack.back();
        operandStack.pop_back();
        char op = operatorStack.back();
        operatorStack.pop_back();
        g_tempCount++;
        string t = "t" + to_string(g_tempCount);
        tacLines.push_back(t + " = " + a + " " + op + " " + b);
        operandStack.push_back(t);
    };

    for (auto &tok : toks)
    {
        if (isIdentifierTok(tok) || isNumberTok(tok))
        {
            operandStack.push_back(tok);
        }
        else if (tok == "(")
        {
            operatorStack.push_back('(');
        }
        else if (tok == ")")
        {
            while (!operatorStack.empty() && operatorStack.back() != '(')
                applyOp();
            if (!operatorStack.empty())
                operatorStack.pop_back();
        }
        else
        {
            char op = tok[0];
            while (!operatorStack.empty() && operatorStack.back() != '(' &&
                   precedence(operatorStack.back()) >= precedence(op))
                applyOp();
            operatorStack.push_back(op);
        }
    }
    while (!operatorStack.empty())
        applyOp();

    return operandStack.empty() ? "" : operandStack.back();
}

void generateAssembly(const vector<string> &tacLines, const string &lhs,
                      const string &result, vector<string> &allASM)
{
    string valueInR0 = "";

    for (auto &t : tacLines)
    {
        size_t eqPos = t.find('=');
        string tname = trim(t.substr(0, eqPos));
        string rest = trim(t.substr(eqPos + 1));

        stringstream rs(rest);
        string a, opSym, b;
        rs >> a >> opSym >> b;

        string opName = (opSym == "+") ? "ADD" : (opSym == "-") ? "SUB"
                                             : (opSym == "*")   ? "MUL"
                                                                : "DIV";

        if (a != valueInR0)
        {
            if (isNumberTok(a))
                allASM.push_back("MOV #" + a + ", R0;");
            else
                allASM.push_back("MOV " + a + ", R0;");
        }

        if (isNumberTok(b))
            allASM.push_back(opName + " #" + b + ", R0;");
        else
            allASM.push_back(opName + " " + b + ", R0;");

        valueInR0 = tname;
    }

    if (!tacLines.empty() && result == valueInR0)
    {
        allASM.push_back("MOV R0, " + lhs + ";");
    }
    else if (isNumberTok(result))
    {
        allASM.push_back("MOV #" + result + ", " + lhs + ";");
    }
    else
    {
        allASM.push_back("MOV " + result + ", " + lhs + ";");
    }
}

void stage3_run(const vector<string> &statements)
{
    vector<string> allTAC;
    vector<string> allASM;

    for (auto &stmt : statements)
    {
        size_t eq = stmt.find('=');
        string lhs = trim(stmt.substr(0, eq));
        string rhs = trim(stmt.substr(eq + 1));

        vector<string> toks = tokenizeExpr(rhs);
        vector<string> tacLines;
        string result = generateTAC(toks, tacLines);

        for (auto &t : tacLines)
            allTAC.push_back(t);
        allTAC.push_back(lhs + " = " + result);

        generateAssembly(tacLines, lhs, result, allASM);
    }

    cout << "step-3: Intermediate Code + Assembly Code Output: " << endl;
    cout << "\nThree Address Code:" << endl;
    for (auto &t : allTAC)
        cout << t << endl;

    cout << "\nAssembly Code:" << endl;
    for (auto &a : allASM)
        cout << a << endl;
}

int main()
{
    // Redirect all cout output to output.txt
    ofstream fout("output.txt");
    if (!fout)
    {
        cerr << "Error creating output.txt\n";
        return 1;
    }

    streambuf *old = cout.rdbuf(fout.rdbuf());

    vector<string> statements = stage1_run();

    bool accepted = stage2_run(statements);
    if (accepted)
    {
        stage3_run(statements);
    }

    cout.rdbuf(old);
    fout.close();

    return 0;
}
