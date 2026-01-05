#include <iostream>
#include <string>
#include <cctype>
using namespace std;

int nextchar()
{
    int c = cin.get();
    if (c == '\r')
        return nextchar();
    return c;
}

bool IsLetter(int c)
{
    return c != EOF && (isalpha((unsigned char)c) || c == '_');
}

bool IsDigit(int c)
{
    return c != EOF && isdigit((unsigned char)c);
}

bool IsSpace(int c)
{
    return c != EOF && isspace((unsigned char)c);
}

bool IsKeyword(const string &s)
{
    static const string kw[] = {
        "int", "float", "string", "if", "else", "while",
        "for", "return", "main"};
    for (const auto &k : kw)
        if (s == k)
            return true;
    return false;
}

string scanner()
{
    string lexeme;
    int c = nextchar();

    while (c != EOF)
    {
        if (IsSpace(c))
        {
            c = nextchar();
            continue;
        }

        if (IsLetter(c))
        {
            lexeme.clear();
            lexeme.push_back((char)c);
            while (true)
            {
                int p = cin.peek();
                if (p != EOF && (IsLetter(p) || IsDigit(p)))
                {
                    lexeme.push_back((char)nextchar());
                }
                else
                    break;
            }
            if (IsKeyword(lexeme))
                return "KEYWORD(" + lexeme + ")";
            return "ID(" + lexeme + ")";
        }

        if (IsDigit(c) || (c == '.' && IsDigit(cin.peek())))
        {
            lexeme.clear();
            if (c == '.')
            {
                lexeme.push_back('.');
                lexeme.push_back((char)nextchar());
            }
            else
            {
                lexeme.push_back((char)c);
            }

            while (true)
            {
                int p = cin.peek();
                if (p != EOF && IsDigit(p))
                    lexeme.push_back((char)nextchar());
                else
                    break;
            }

            if (cin.peek() == '.')
            {
                nextchar();
                lexeme.push_back('.');
                while (true)
                {
                    int p = cin.peek();
                    if (p != EOF && IsDigit(p))
                        lexeme.push_back((char)nextchar());
                    else
                        break;
                }
            }

            if (lexeme.find('.') != string::npos)
                return "FLOAT(" + lexeme + ")";
            else
                return "INT(" + lexeme + ")";
        }

        if (c == '.')
        {
            return "OP(.)";
        }

        if (c == '<' || c == '>' || c == '!' || c == '=' ||
            c == '+' || c == '-' || c == '*' || c == '&' ||
            c == '|' || c == '%')
        {
            int p = cin.peek();
            if (c == '<' && p == '=')
            {
                nextchar();
                return "OP(<=)";
            }
            if (c == '>' && p == '=')
            {
                nextchar();
                return "OP(>=)";
            }
            if (c == '!' && p == '=')
            {
                nextchar();
                return "OP(!=)";
            }
            if (c == '=' && p == '=')
            {
                nextchar();
                return "OP(==)";
            }
            if (c == '+' && p == '+')
            {
                nextchar();
                return "OP(++)";
            }
            if (c == '+' && p == '=')
            {
                nextchar();
                return "OP(+=)";
            }
            if (c == '-' && p == '-')
            {
                nextchar();
                return "OP(--)";
            }
            if (c == '-' && p == '=')
            {
                nextchar();
                return "OP(-=)";
            }
            if (c == '*' && p == '=')
            {
                nextchar();
                return "OP(*=)";
            }
            if (c == '&' && p == '&')
            {
                nextchar();
                return "OP(&&)";
            }
            if (c == '&' && p == '=')
            {
                nextchar();
                return "OP(&=)";
            }
            if (c == '|' && p == '|')
            {
                nextchar();
                return "OP(||)";
            }
            if (c == '|' && p == '=')
            {
                nextchar();
                return "OP(|=)";
            }
            if (c == '%' && p == '=')
            {
                nextchar();
                return "OP(%=)";
            }

            string s(1, (char)c);
            return "OP(" + s + ")";
        }

        if (c == '/')
        {
            int p = cin.peek();
            if (p == '/')
            {
                lexeme = "//";
                nextchar();
                int ch = nextchar();
                while (ch != '\n' && ch != EOF)
                {
                    if (ch != '\r')
                        lexeme.push_back((char)ch);
                    ch = nextchar();
                }
                return "COMMENT(" + lexeme + ")";
            }
            else if (p == '*')
            {
                lexeme = "/*";
                nextchar();
                int ch = nextchar();
                while (true)
                {
                    if (ch == EOF)
                        return "ERROR(Unclosed comment)";
                    if (ch == '*')
                    {
                        int p2 = cin.peek();
                        if (p2 == '/')
                        {
                            nextchar();
                            lexeme += "*/";
                            return "COMMENT(" + lexeme + ")";
                        }
                    }
                    if (ch != '\r')
                        lexeme.push_back((char)ch);
                    ch = nextchar();
                }
            }
            else if (p == '=')
            {
                nextchar();
                return "OP(/=)";
            }
            else
            {
                return "OP(/)";
            }
        }

        if (c == '"')
        {
            lexeme.clear();
            lexeme.push_back('"');
            int ch = nextchar();
            while (ch != '"' && ch != EOF)
            {
                if (ch == '\\')
                {
                    lexeme.push_back('\\');
                    ch = nextchar();
                    if (ch != EOF)
                        lexeme.push_back((char)ch);
                }
                else
                    lexeme.push_back((char)ch);
                ch = nextchar();
            }
            if (ch == '"')
            {
                lexeme.push_back('"');
                return "STRING(" + lexeme + ")";
            }
            return "ERROR(Unclosed string)";
        }

        if (c == ';' || c == ',' || c == '(' || c == ')' || c == '{' || c == '}' || c == '[' || c == ']')
        {
            char tmp = (char)c;
            return string("SEPARATOR(") + tmp + ")";
        }

        {
            string invalid(1, (char)c);
            return "ERROR(" + invalid + ")";
        }
    }

    return "EOF";
}

int main()
{
    cout << "Enter C++ code:\n";
    while (true)
    {
        string token = scanner();
        if (token == "EOF")
            break;
        cout << token << endl;
    }
    return 0;
}
