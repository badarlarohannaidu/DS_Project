#include "global.h"
/**
 * @brief 
 * SYNTAX: R <- JOIN relation_name1, relation_name2 ON column_name1 bin_op column_name2
 */
bool syntacticParseJOIN()
{
    logger.log("syntacticParseJOIN");
    if (tokenizedQuery.size() != 9 || tokenizedQuery[5] != "ON")
    {
        cout << "SYNTAC ERROR" << endl;
        return false;
    }
    parsedQuery.queryType = JOIN;
    parsedQuery.joinResultRelationName = tokenizedQuery[0];
    parsedQuery.joinFirstRelationName = tokenizedQuery[3];
    parsedQuery.joinSecondRelationName = tokenizedQuery[4];
    parsedQuery.joinFirstColumnName = tokenizedQuery[6];
    parsedQuery.joinSecondColumnName = tokenizedQuery[8];

    string binaryOperator = tokenizedQuery[7];
    if (binaryOperator == "<")
        parsedQuery.joinBinaryOperator = LESS_THAN;
    else if (binaryOperator == ">")
        parsedQuery.joinBinaryOperator = GREATER_THAN;
    else if (binaryOperator == ">=" || binaryOperator == "=>")
        parsedQuery.joinBinaryOperator = GEQ;
    else if (binaryOperator == "<=" || binaryOperator == "=<")
        parsedQuery.joinBinaryOperator = LEQ;
    else if (binaryOperator == "==")
        parsedQuery.joinBinaryOperator = EQUAL;
    else if (binaryOperator == "!=")
        parsedQuery.joinBinaryOperator = NOT_EQUAL;
    else
    {
        cout << "SYNTAX ERROR" << endl;
        return false;
    }
    return true;
}

bool semanticParseJOIN()
{
    logger.log("semanticParseJOIN");

    if (tableCatalogue.isTable(parsedQuery.joinResultRelationName))
    {
        cout << "SEMANTIC ERROR: Resultant relation already exists" << endl;
        return false;
    }

    if (!tableCatalogue.isTable(parsedQuery.joinFirstRelationName) || !tableCatalogue.isTable(parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Relation doesn't exist" << endl;
        return false;
    }

    if (!tableCatalogue.isColumnFromTable(parsedQuery.joinFirstColumnName, parsedQuery.joinFirstRelationName) || !tableCatalogue.isColumnFromTable(parsedQuery.joinSecondColumnName, parsedQuery.joinSecondRelationName))
    {
        cout << "SEMANTIC ERROR: Column doesn't exist in relation" << endl;
        return false;
    }
    return true;
}

void executeJOIN()
{
    logger.log("executeJOIN");

    Table* table1 = tableCatalogue.getTable(parsedQuery.joinFirstRelationName);
    Table* table2 = tableCatalogue.getTable(parsedQuery.joinSecondRelationName);

    bool isTable1Smaller = table1->rowCount <= table2->rowCount;

    int smallerTableIndex = isTable1Smaller ? table1->getColumnIndex(parsedQuery.joinFirstColumnName)
                                            : table2->getColumnIndex(parsedQuery.joinSecondColumnName);
    int largerTableIndex = isTable1Smaller ? table2->getColumnIndex(parsedQuery.joinSecondColumnName)
                                           : table1->getColumnIndex(parsedQuery.joinFirstColumnName);

    vector<string> rescol;
    if (isTable1Smaller)
    {
        rescol.insert(rescol.end(), table1->columns.begin(), table1->columns.end());
        rescol.insert(rescol.end(), table2->columns.begin(), table2->columns.end());
    }
    else
    {
        rescol.insert(rescol.end(), table2->columns.begin(), table2->columns.end());
        rescol.insert(rescol.end(), table1->columns.begin(), table1->columns.end());
    }
    Table* restable = new Table(parsedQuery.joinResultRelationName, rescol);

    unordered_map<int, vector<vector<int>>> hashTable;

    Cursor smallerCursor = isTable1Smaller ? table1->getCursor() : table2->getCursor();
    vector<int> smallerRow = smallerCursor.getNext();
    while (!smallerRow.empty())
    {
        int hashKey = smallerRow[smallerTableIndex];
        hashTable[hashKey].push_back(smallerRow);
        smallerRow = smallerCursor.getNext();
    }

    Cursor largerCursor = isTable1Smaller ? table2->getCursor() : table1->getCursor();
    vector<int> largerRow = largerCursor.getNext();
    vector<int> resrow;
    resrow.reserve(restable->columnCount);

    while (!largerRow.empty())
    {
        int hashKey = largerRow[largerTableIndex];
        if (hashTable.find(hashKey) != hashTable.end())
        {
            for (const auto& matchingRow : hashTable[hashKey])
            {
                if (isTable1Smaller)
                {
                    resrow = matchingRow;
                    resrow.insert(resrow.end(), largerRow.begin(), largerRow.end());
                }
                else
                {
                    resrow = largerRow;
                    resrow.insert(resrow.end(), matchingRow.begin(), matchingRow.end());
                }
                restable->writeRow<int>(resrow);
            }
        }
        largerRow = largerCursor.getNext();
    }

    restable->blockify();
    tableCatalogue.insertTable(restable);
    return;
}