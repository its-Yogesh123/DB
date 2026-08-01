# WHEN MONTH(s.sale_date) IN (12,1,2) THEN 'Winter' rather than multiplr OR
# Mysql re-write the aliase like using in group by with same aliase in case


## LIKE 
- For wild-card matching
- LIKE vs REGEXP

```sql
SELECT COALESCE(dept, 'Unknown') AS department,
       COUNT(*)
FROM Employees
GROUP BY COALESCE(dept, 'Unknown');
```

```sql
Select case end as season from table
GROUP BY season
-- valid in MYsql btu not in Standard SQL
```
# Clause
-  A clause is a built-in structural component or keyword used to form a complete query.
# Order Of Execution
```sql
FROM
JOIN
WHERE
GROUP BY
HAVING
SELECT
ORDER BY
OFFSET
LIMIT
```

## Group By 


### Group by with **Dates**
1. Month
```sql
SELECT 
    MONTH(order_date) AS month_no,
FROM orders
GROUP BY MONTH(order_date)
```
`Note : These also grouped : 2025-01 and 2026-01 `

2. Aggregate by Month + Year
```sql
SELECT 
    YEAR(order_date) AS year,
    MONTH(order_date) AS month_no,
FROM orders
GROUP BY YEAR(order_date), MONTH(order_date)
```

2. Alternate
```sql
SELECT 
    DATE_FORMAT(order_date, '%Y-%m') AS month,
FROM orders
GROUP BY DATE_FORMAT(order_date, '%Y-%m');
```

- for name use MONTHNAME() 

# Aggregation Methods
## Count
1. Count(\*) : 
    - How many rows came after filtering
    - COUNT(\*) does not care whether any column has NULL.
    - It just counts rows.
```sql
COUNT(*)
```
2. Count(column_name) : 
    - counts only rows where that column is NOT NULL.
```sql
SELECT COUNT(salary) 
FROM employees;
```
3. Count(DISTINCT column_name) : 
    - Counts unique non-NULL values.
```sql
SELECT COUNT(DISTINCT salary) 
FROM employees;
```

4. COUNT() with GROUP BY
    - Used when you want counts per category / per group.
    - GROUP BY makes mini-groups, and COUNT() operates on rows inside each group.

5. Conditional Count
    - CASE WHEN condition THEN 1 END
    - if condition true return 1 else `NULL` as no else
    - count(....) then counts only non-NULL values (i.e. all ones).
```sql
SELECT COUNT(CASE WHEN salary > 50000 THEN 1 END) AS high_salary_count
FROM employees;
-- OR WE CAN DO COUNT USING SUM
SELECT SUM(CASE WHEN salary > 50000 THEN 1 ELSE 0 END) AS high_salary_count
FROM employees;
```

`Difference: WHERE filters rows before grouping
HAVING filters groups after grouping`
 
### Count(\*) vs Count(1)
- Both Behave same => give row counts
COUNT(*)
Counts rows directly.

COUNT(1)
- It is same like having CASE but condition alwaye true for all rows and return 1 eventually we are doing short-circuiting the expression
```sql
COUNT(CASE WHEN 1 THEN 1 END)
-- both same
COUNT(1)
```

So practically same. 



---
```Because MySQL does alias resolution before/while planning the query. So we can use alias that are created in Select```

```sql
SELECT DATE_FORMAT(trans_date, '%Y-%m') AS month
FROM Transactions
GROUP BY month, country
-- month alias crearted in select but can be used in Group By 
```


---

# DATE IN MySQL

- CURDATE() or CURRENT_DATE `For current Date only no time`
- NOW() or CURRENT_TIMESTAMP `Date + time`
```sql
select CURDATE();
-- or
select CURRENT_DATE;
-- 
select NOW();
-- or
select CURRENT_TIMESTAMP
```

## Units
```sql
DAY
WEEK
MONTH
YEAR
HOUR
MINUTE
SECOND
--  AND
DAY_HOUR
DAY_MINUTE
DAY_SECOND
HOUR_MINUTE
HOUR_SECOND
MINUTE_SECOND

-- example
SELECT DATE_ADD('2026-03-27 10:00:00', INTERVAL '1:30' HOUR_MINUTE);
```
## 1. Date arithmetic in MySQL
1. Addition
```sql
--  DATE_ADD()  method
SELECT DATE_ADD('2026-03-27', INTERVAL 5 DAY);
-- Or via + Interval
SELECT '2026-03-27' + INTERVAL 5 DAY;
```
2. Substraction
```sql
--  DATE_SUB()  method
SELECT DATE_SUB('2026-03-27', INTERVAL 5 DAY);
-- Or via + Interval
SELECT '2026-03-27' - INTERVAL 5 DAY;
```
3. Week, Years, Month
```sql
SELECT DATE_ADD('2026-03-27', INTERVAL 2 MONTH);
SELECT DATE_ADD('2026-03-27', INTERVAL 1 YEAR);
SELECT DATE_ADD('2026-03-27', INTERVAL 3 WEEK);
SELECT DATE_SUB('2026-03-27', INTERVAL 3 WEEK);
SELECT DATE_ADD('2026-03-27 10:00:00', INTERVAL 5 HOUR);
```
4. Difference b/w **2 dates**
    - Using `-` ❌
    - DATEDIFF => `only gives difference in days.`
        - Resule may +ive, -ive or zero (acc. to order of input)
    - TIMESTAMPDIFF() - `Returns difference in any unit.`
        - TIMESTAMPDIFF(unit, start, end)
        - No abs value may return -ive depend or start/end date
        - dosen't support combined units
```sql
SELECT '2026-03-27' - '2026-03-20'; 
-- just treat like string and will sub prefix int values not like date
-- or 
SELECT DATEDIFF('2026-03-27', '2026-03-20');
-- or
SELECT TIMESTAMPDIFF(MONTH, '2025-01-01', '2026-03-01');
```
## Date arithmetic inside GROUP BY
- Used for monthly / yearly reports.
```sql
SELECT DATE_FORMAT(order_date, '%Y-%m') AS month,
       COUNT(*) AS total_orders
FROM Orders
GROUP BY month;
```

##  Important `edge cases`
### 1. Month arithmetic can shift weirdly
- SQL adjusts it to a valid date (depending on DB behavior).
```sql
SELECT DATE_ADD('2026-01-31', INTERVAL 1 MONTH);
```
### 2. Leap year issues
```sql
SELECT DATE_ADD('2024-02-29', INTERVAL 1 YEAR);
--  Since 2025-02-29 doesn’t exist, DB adjusts accordingly.
```

`So always be careful with:`
- end of month
- leap year
- timezone
- datetime vs date

### 3. DATE vs DATETIME

```sql
--  DATE
2026-03-27
-- DATETIME
2026-03-27 14:30:00
```
Note : comparing them directly, time may affect results.
```sql
-- created_at is timestamp i.e DATETIME ans CURDATE() is DATE
WHERE created_at >= NOW() - INTERVAL 1 DAY 
-- this is for past 24 hours (not like day)
WHERE DATE(created_at) >= CURDATE() - INTERVAL 1 DAY
-- this is for past 1 day (daywise)


--  Issue =>
-- 25 5.00 PM -> 26 5.00 PM now if i'm using past 24 hour then 25 4.00 PM will not count in yesterday
```

### Queries 

1. Find records from last 7 days
2. Find users whose subscription expires in 3 days
3. Find orders older than 30 days
4. Find age of order in days
5. Find rows from this month
6. Find rows in next 7 days
7. Find expired subscriptions
8. Find subscriptions status expired,active or expired in 7 days
9. Find subscriptions status expired,active or expired in 7 days

---

# CASE IN SQL
```sql
CASE
    WHEN R % 2 = 0 THEN 'Even'
    WHEN R % 3 = 0 THEN 'Divisible by 3'
    ELSE 'Odd'
END AS result
```

---

### Aggregation ques
1. Customers Who Bought All Products

```sql
SELECT T.customer_id
FROM (SELECT DISTINCT customer_id FROM Customer) T
CROSS JOIN PRODUCT P
LEFT JOIN Customer C 
ON C.customer_id = T.customer_id AND C.product_key = P.product_key
GROUP BY T.customer_id
HAVING COUNT(CASE WHEN C.CUSTOMER_ID IS NULL THEN 1 END) =0
;




-- OPTIMAL WAY
SELECT customer_id
FROM Customer
GROUP BY customer_id
HAVING COUNT(DISTINCT product_key) = (SELECT COUNT(*) FROM Product);
```



WHERE S1.RATED = MAX(S1.RATED) ???
union all vs union
() union ()
CAASE



---

# ANY / ALL OPERATOR 
- ANY : The condition should be true for at least one value returned by the subquery.
```sql
-- QUERY : Find employees whose salary is greater than ANY IT employee salary.
SELECT *
FROM Employees
WHERE salary > ANY
(
    SELECT salary
    FROM Employees
    WHERE dept='IT'
);
```

- ALL : Condition must be true for every value returned by the subquery.
```sql
-- QUERY : Find employees whose salary is greater than every IT employee salary.
SELECT *
FROM Employees
WHERE salary > ALL
(
    SELECT salary
    FROM Employees
    WHERE dept='IT'
);
```

---
# WINDOW FUNCTION
- A window function performs calculations across a set of rows related to the current row, without collapsing rows.

```css
/* order of execution */ 
1. FROM → load data
2. WHERE → filter rows
3. GROUP BY → aggregate (if any)
4. WINDOW FUNCTION → applied AFTER aggregation
5. SELECT → final output
...

```
```sql
GROUP BY → reduces rows
WINDOW FUNCTION → keeps rows, adds extra info

-- syntax
function_name() OVER (
    PARTITION BY column
    ORDER BY column
)
```

## PARTITION BY
- Make logicall partition not physically like group by
```sql
GROUP BY → physically groups rows
PARTITION BY → logically groups rows
```

## ORDER BY in Window
- Process each row in each partition
```sql
RANK() OVER (ORDER BY salary DESC)
--  OR WITH PARTITION
RANK() OVER (
    PARTITION BY DEPARTMENT
    ORDER BY salary DESC)
```

## WINDOW FUNCTIONS
1. ROW_NUMBER()
2. RANK()
3. DENSE_RANK()
4. SUM() / AVG()
5. LAG()
    ```cpp
    
    LAG(column_name, offset, default_value)
    OVER ()
    /*
    1. column_name - The column whose previous value you want.
    2. offset - How many rows back. Default = 1
        LAG(salary, 2)
        means:
        "give value from 2 rows before"

    3. default_value
    What to return if previous row doesn't exist.
    */
    ```
6. LEAD()
7. FIRST_VALUE(COL_NAME) : when we have to get 1st value in group of any co
    - LC - 3421
8. LAST_VALUE(COL_NAME)
    - LC - 3421
## WINDOW Frames
### Runnign Sum vs total Sum
```sql
Select 
SUM() over(order by column) as running_sum,
SUM() over() as total_sum,
```
## Questions types
1. Second highest salary
2. Top 3 per department
3. Running total
4. Rank employees
5. Find consecutive values
6. Compare current vs previous row



# Offset Vs Limit
- Both clauses are used for pagination (retrieving data in chunks).
- IN MYSQL OFFSET cann't used sirectly (must be with LIMIT)
- `LIMIT` : Specifies how many rows to return
    - Control counts of rows returned
- `OFFSET` : Specifies how many rows to skip before returning rows
    - Control starting position

## Pagination
```sql
-- first page
SELECT * FROM students
LIMIT 10 OFFSET 0;

-- second page
SELECT * FROM students
LIMIT 10 OFFSET 10;

-- third page
SELECT * FROM students
LIMIT 10 OFFSET 20;
```

# Common Table Expression
- Start with `WITH` keyword
- Like alias of a subquery (write once used multiple times)
    - Readability
    - Reuse

```sql
WITH CTE_NAME AS (
    SELECT * FROM TABLE1;
);
```
## CTEs Chains or MULTIPLE CTEs
```sql
--  MULTIPLE CTEs
WITH cte1 AS (
    SELECT *
    FROM employees
),
cte2 AS (
    SELECT *
    FROM cte1
    WHERE salary > 50000
)
SELECT *
FROM cte2;
```

```
employees
    ↓
cte1
    ↓
cte2
    ↓
final query
```

## Recursive CTE
- It is a special type of CTE that references itself
- For Hierarchies, Tree structures, Organization charts, Generating sequences

- It consists 3 core parts:
    - The Anchor Member (Base Case): An initial query that returns the base level of the hierarchy.
    - The Recursive Member: A query that joins the CTE back to the original table to get the next level.
    - The Termination Condition: Built into the join logic so the recursion stops when no more rows are returned.
### Generate Number 1 to 5
```sql
WITH RECURSIVE numbers AS (
    SELECT 1 AS n

    UNION ALL

    SELECT n + 1
    FROM numbers
    WHERE n < 5
)

SELECT *
FROM numbers;
```
```bash
1
2
3
4
5
```




# Union vs Group By
ASk:
- Am I calculating several unrelated aggregates and then putting them into one table?

If yes 
- → consider UNION.

or
- Can I assign each row a category and then group?

If yes 
- → consider CASE WHEN + GROUP BY.

# Expand → Flag/Validation → Aggregate Pattern

## Expand 
- STRING_SPLIT()
```sql
SELECT value
FROM STRING_SPLIT('A,B,C,D', ',');
-- output
A,B,C,D

↓

A
B
C
D
```

- CROSS APPLY : apply STRING_SPLIT on all rows
```sql
SELECT *
FROM T
CROSS APPLY STRING_SPLIT(names, ',');
```

- Valid IP Address
- Consecutive Login Days
- Products bought by all customers
- Students passing all subjects
- Finding duplicate emails




# DDL (Data Definition Language)

- DDL consists of SQL commands used to create, modify, and delete the structure of database objects, such as tables, databases, indexes, and views
- DDL changes the blueprint (schema) of the database, not the actual data.

## 1. Create
## 2. Alter
## 3. Truncate
## 4. Drop
