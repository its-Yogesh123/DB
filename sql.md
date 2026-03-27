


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
    - count(....)
    - then counts only non-NULL values (i.e. all ones).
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
