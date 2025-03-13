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
    Table table1 = *(tableCatalogue.getTable(parsedQuery.joinFirstRelationName));
    Table table2 = *(tableCatalogue.getTable(parsedQuery.joinSecondRelationName));
    int ind1= table1.getColumnIndex(parsedQuery.joinFirstColumnName);
    int ind2=table2.getColumnIndex(parsedQuery.joinSecondColumnName);
    vector<string> rescol;
    rescol.insert(rescol.end(),table1.columns.begin(),table1.columns.end());
    rescol.insert(rescol.end(),table2.columns.begin(),table2.columns.end());
    Table* restable= new Table(parsedQuery.joinResultRelationName,rescol);
    Cursor cursor1 = table1.getCursor();
    Cursor cursor2 = table2.getCursor();

    vector<int> row1 = cursor1.getNext();
    vector<int> row2 = cursor2.getNext();;
    vector<int> resrow;
    resrow.reserve(restable->columnCount);
    vector<vector<vector<int>>> hash1(7),hash2(7);
    while(!row1.empty()){
        hash1[row1[ind1]%7].push_back(row1);
        row1=cursor1.getNext();
    }
    while(!row2.empty()){
        hash2[row2[ind2]%7].push_back(row2);
        row2=cursor2.getNext();
    }
    for(int i=0;i<7;i++){
        map<int,vector<vector<int>>> hashz;
        for (const auto& row : hash1[i]) {
         hashz[row[ind1]].push_back(row);   
        }
        for (const auto& row : hash2[i]) {
         if (hashz.find(row[ind2]) != hashz.end()){
            for (const auto& row1 : hashz[row[ind2]]){
                    cout<<row1[ind1]<<" "<<row[ind2]<<"\n";
                    resrow=row1;
                    resrow.insert(resrow.end(),row.begin(),row.end());
                    restable->writeRow<int>(resrow);
            }
         } 
        }
    }
    restable->blockify();
    tableCatalogue.insertTable(restable);
    return;
}