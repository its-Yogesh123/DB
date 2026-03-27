
# Order Of Execution
```sql
FROM
WHERE
GROUP BY
HAVING
SELECT
ORDER BY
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
        - Always return absolute value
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
