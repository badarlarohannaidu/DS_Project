#include "global.h"
/**
 * @brief 
 * SYNTAX: INSERT INTO table_name ( col1 = val1 , col2 = val2 , col3 = val3 … )
 *            0     1     2        3   4   5      6   7   8      9   10  ...
 * where the parentheses and commas are NOT included in the tokens.
 */            
bool syntacticParseINSERT()
{
    logger.log("syntacticParseINSERT");
    
    if (tokenizedQuery.size() < 6 || tokenizedQuery[0] != "INSERT" || tokenizedQuery[1] != "INTO")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    
    parsedQuery.queryType = INSERT;
    parsedQuery.insertRelationName = tokenizedQuery[2];
    
    for (int i = 3; i < tokenizedQuery.size(); i += 3)
    {
        if (i + 2 >= tokenizedQuery.size())
        {
            cout << "SYNTAX ERROR" << endl;
            return false;
        }
        
        if (tokenizedQuery[i+1] != "=")
        {
            cout << "SYNTAX ERROR" << endl;
            return false;
        }
        
        string columnName = tokenizedQuery[i];
        string valueStr = tokenizedQuery[i+2];
        
        parsedQuery.insertColumnNames.push_back(columnName);
        
        regex numeric("[-]?[0-9]+");
        if (regex_match(valueStr, numeric))
            parsedQuery.insertValues.push_back(stoi(valueStr));
        else
        {
            cout << "SYNTAX ERROR" << endl;
            return false;
        }
    }
    
    if (parsedQuery.insertColumnNames.size() == 0)
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    
    return true;
}

bool semanticParseINSERT()
{
    logger.log("semanticParseINSERT");
    
    if (!tableCatalogue.isTable(parsedQuery.insertRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }
    
    for (string columnName : parsedQuery.insertColumnNames)
    {
        if (!tableCatalogue.isColumnFromTable(columnName, parsedQuery.insertRelationName))
        {
            cout << "SEMANTIC ERROR: Column " << columnName << " doesn't exist in relation" << endl;
            return false;
        }
    }
    
    return true;
}

void executeINSERT()
{
    logger.log("executeINSERT");
    cout << "Executing INSERT" << endl;
    return;
}