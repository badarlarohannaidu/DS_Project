#include "global.h"
/**
 * @brief 
 * SYNTAX: res_table <- SEARCH FROM table_name WHERE column_name1 bin_op [column_name2 | int_literal] 
 *              0     1     2    3      4       5       6            7                  8
 */            
bool syntacticParseSEARCH()
{
    logger.log("syntacticParseSEARCH");
    if (tokenizedQuery.size() != 9 || tokenizedQuery[3] != "FROM" || tokenizedQuery[5] != "WHERE")
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = SEARCH;
    parsedQuery.searchResultRelationName = tokenizedQuery[0];
    parsedQuery.searchRelationName = tokenizedQuery[4];
    parsedQuery.searchFirstColumnName = tokenizedQuery[6];

    string binaryOperator = tokenizedQuery[7];
    if (binaryOperator == "<")
        parsedQuery.searchBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.searchBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.searchBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.searchBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.searchBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.searchBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    regex numeric("[-]?[0-9]+");
    string secondArgument = tokenizedQuery[8];
    if (regex_match(secondArgument, numeric))
    {
        parsedQuery.searchType = INT_LITERAL;
        parsedQuery.searchIntLiteral = stoi(secondArgument);
    }
    else
    {
        parsedQuery.selectType = COLUMN;
        parsedQuery.searchSecondColumnName = secondArgument;
    }
    return true;
}

bool semanticParseSEARCH()
{
    logger.log("semanticParseSEARCH");

    if (tableCatalogue.isTable(parsedQuery.searchResultRelationName))
    {
        cout << "SEMANTIC ERROR: Resultant relation already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.searchRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.searchFirstColumnName, parsedQuery.searchRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }

    if (parsedQuery.selectType == COLUMN)
    {
        if (!tableCatalogue.isColumnFromTable(parsedQuery.searchSecondColumnName, parsedQuery.searchRelationName))
        {
            cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
            return false;
        }
    }
    return true;
}

void executeSEARCH()
{
    logger.log("executeSEARCH");
    cout << "Executing SEARCH" << endl;
    return;
}