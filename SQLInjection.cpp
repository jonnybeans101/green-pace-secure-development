#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <regex>
#include <sqlite3.h>

using namespace std;

using user_record = tuple<string, string, string>;

// SQLite callback used by SELECT statements. Each returned row is stored so it
// can be displayed after the query finishes.
int callback(void* data, int argc, char** argv, char** /*columnNames*/)
{
    auto* records = static_cast<vector<user_record>*>(data);

    string id = (argc > 0 && argv[0] != nullptr) ? argv[0] : "NULL";
    string name = (argc > 1 && argv[1] != nullptr) ? argv[1] : "NULL";
    string password = (argc > 2 && argv[2] != nullptr) ? argv[2] : "NULL";

    records->emplace_back(id, name, password);
    return 0;
}

// Executes a SQL statement only after checking it for the SQL-injection form
// required by the assignment: OR value=value, where value is a numeric SQL
// literal or a quoted string. The back-reference (\\1) requires the value on
// both sides of '=' to be identical.
bool run_query(sqlite3* db, const string& sql, vector<user_record>& records)
{
    records.clear();

    static const regex suspected_injection(
        R"(\b[oO][rR]\s+('(?:''|[^'])*'|"(?:""|[^"])*"|[-+]?(?:0[xX][0-9A-Fa-f]+|(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][-+]?[0-9]+)?))\s*=\s*\1\s*;?\s*$)"
    );

    // Defensive check happens before sqlite3_exec(), so a detected attack is
    // never sent to the database engine.
    if (regex_search(sql, suspected_injection))
    {
        cout << "WARNING: Possible SQL injection attack detected. Query blocked." << endl;
        cout << "Rejected SQL: " << sql << endl;
        return false;
    }

    char* error_message = nullptr;
    int result = sqlite3_exec(db, sql.c_str(), callback, &records, &error_message);

    if (result != SQLITE_OK)
    {
        cerr << "Data failed to be queried from USERS table. ERROR = "
             << (error_message != nullptr ? error_message : "Unknown SQLite error")
             << endl;
        sqlite3_free(error_message);
        return false;
    }

    return true;
}

// Helper used to demonstrate that the defensive run_query() function blocks
// several versions of the required OR value=value attack.
bool run_query_injection(sqlite3* db, const string& base_query,
                         const string& injection,
                         vector<user_record>& records)
{
    return run_query(db, base_query + injection, records);
}

void display_records(const string& sql, const vector<user_record>& records)
{
    cout << "SQL: " << sql << endl;
    cout << records.size() << " records found." << endl;

    for (const auto& record : records)
    {
        cout << "User: " << get<1>(record)
             << " [UID=" << get<0>(record)
             << " PWD=" << get<2>(record) << "]" << endl;
    }
    cout << endl;
}

int main()
{
    cout << "SQL Injection Example" << endl;

    sqlite3* db = nullptr;
    char* error_message = nullptr;

    // Use an in-memory SQLite database, as required by the starter activity.
    int result = sqlite3_open(":memory:", &db);
    if (result != SQLITE_OK)
    {
        cerr << "Failed to connect to the database and terminating. ERROR="
             << sqlite3_errmsg(db) << endl;
        if (db != nullptr)
        {
            sqlite3_close(db);
        }
        return 1;
    }

    cout << "Connected to the database." << endl;

    const string create_users =
        "CREATE TABLE USERS("
        "ID INT PRIMARY KEY     NOT NULL,"
        "NAME           TEXT    NOT NULL,"
        "PASSWORD       TEXT    NOT NULL);";

    result = sqlite3_exec(db, create_users.c_str(), nullptr, nullptr, &error_message);
    if (result != SQLITE_OK)
    {
        cerr << "Failed to create USERS table. ERROR = "
             << (error_message != nullptr ? error_message : "Unknown SQLite error")
             << endl;
        sqlite3_free(error_message);
        sqlite3_close(db);
        return 1;
    }

    cout << "USERS table created." << endl;

    const string insert_users =
        "INSERT INTO USERS (ID, NAME, PASSWORD)VALUES (1, 'Fred', 'Flinstone');"
        "INSERT INTO USERS (ID, NAME, PASSWORD)VALUES (2, 'Barney', 'Rubble');"
        "INSERT INTO USERS (ID, NAME, PASSWORD)VALUES (3, 'Wilma', 'Flinstone');"
        "INSERT INTO USERS (ID, NAME, PASSWORD)VALUES (4, 'Betty', 'Rubble');";

    error_message = nullptr;
    result = sqlite3_exec(db, insert_users.c_str(), nullptr, nullptr, &error_message);
    if (result != SQLITE_OK)
    {
        cerr << "Data failed to insert to USERS table. ERROR = "
             << (error_message != nullptr ? error_message : "Unknown SQLite error")
             << endl;
        sqlite3_free(error_message);
        sqlite3_close(db);
        return 1;
    }

    vector<user_record> records;

    // Normal query: should return all four users.
    const string all_users = "SELECT * from USERS";
    if (run_query(db, all_users, records))
    {
        display_records(all_users, records);
    }

    // Normal WHERE query: should return Fred only.
    const string fred_query = "SELECT ID, NAME, PASSWORD FROM USERS WHERE NAME='Fred'";
    if (run_query(db, fred_query, records))
    {
        display_records(fred_query, records);
    }

    // Attack tests required by the assignment. Each one should be detected and
    // blocked before SQLite executes the modified query.
    const vector<string> attacks = {
        " or 1=1;",
        " or 2=2;",
        " or 'hi'='hi';",
        " or 'hack'='hack';"
    };

    for (const string& attack : attacks)
    {
        const string attacked_query = fred_query + attack;
        if (run_query_injection(db, fred_query, attack, records))
        {
            // This branch should not be reached for the attack strings above.
            display_records(attacked_query, records);
        }
        cout << endl;
    }

    sqlite3_close(db);
    return 0;
}
