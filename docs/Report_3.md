
# Report for Phase 3 (Team 2)

This report explains the phase 3 command implementation with a focus on code snippets and key algorithms:

1. **SEARCH**
2. **INSERT**
3. **UPDATE**
4. **DELETE**

# SEARCH Command Implementation Report

## Overview

The `SEARCH` command enables users to query a relation based on a specified filter condition on a single column using a binary operator. The filtered results are stored in a new relation. The syntax for this command is as follows:

## Components of Implementation

The `SEARCH` command is implemented in three primary stages:

### 1. `syntacticParseSEARCH()`

- Validates the structure of the command using token positions.
- Checks the length of the query and presence of keywords `FROM` and `WHERE`.
- Parses and stores components like:
  - Result table name
  - Source table name
  - Column to filter on
  - Binary operator
  - Integer literal for comparison

#### Supported Operators:
| Operator | Meaning         |
|----------|-----------------|
| `<`      | Less than       |
| `>`      | Greater than    |
| `<=` / `=<` | Less than or equal |
| `>=` / `=>` | Greater than or equal |
| `==`     | Equal           |
| `!=`     | Not equal       |

- Uses regex to verify that the comparison value is an integer.

---

### 2. `semanticParseSEARCH()`

- Ensures that:
  - The result table name does not already exist.
  - The source table exists in the catalog.
  - The specified column exists in the source table.

If any condition fails, a **semantic error** is thrown.

---

### 3. `executeSEARCH()`

This function performs the actual data filtering and result generation using B+ Tree indexing for performance.

#### Key Steps:

1. **Fetch Table & Column Index**:
   - The source table is loaded from the catalog.
   - A new result table is created with the same schema.

2. **B+ Tree Search Strategy**:
   - Uses `searchLessThanRange()`, `searchkeyRange()`, or `searchGreaterThanRange()` depending on the operator.
   - Traverses the B+ Tree leaf nodes and filters rows based on the operator logic.

3. **Result Generation**:
   - Filtered rows are written into the result table.
   - `blockify()` is called to optimize storage.

4. **Index Building**:
   - After writing rows, new B+ Trees are built for each column of the result table.

---

## Design Decisions

- **Efficient Search**: B+ Trees are used for indexing and searching, ensuring faster access to filtered data.
- **Operator Logic**: Multiple operator cases are handled explicitly and carefully.
- **Non-destructive Execution**: The original table is never modified. The result is always a new table.
- **Reusability**: B+ Tree structure is reused for index building even in the result table.

# INSERT Command implementation Report

This document explains the implementation of the `INSERT` operation in the database engine, allowing the insertion of values into specified columns of a given table.

## 🧾 Syntax
