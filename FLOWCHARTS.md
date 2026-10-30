# Release 1 Flowcharts

## Symbols

- `( )` — start or end
- `[ ]` — action
- `< >` — decision
- `/ /` — input or output

## 1. Overall Menu

```text
                  (START)
                     |
                     v
       [Set completed orders and revenue to 0]
                     |
                     v
              / Display menu /
                     |
                     v
              / Enter choice /
                     |
                     v
               < Menu choice? >
                /    |    |    \
               /     |    |     \
              1      2    3      0
              |      |    |      |
              v      v    v      v
       [Calculate] [Pay] /Show/  (END)
          price    order  summary
              |      |    |
              +------+------+ 
                     |
                     v
              / Display menu /

Any other choice -> / Display "Invalid option" / -> Display menu
```

## 2. Scenario 1 — Calculate Order Price

```text
                  (START)
                     |
                     v
          < Is an order already active? >
                /                 \
             Yes                   No
              |                     |
              v                     v
 / Display "Complete it first" /  / Enter base price /
              |                     |
              |                     v
              |        < Is base price greater than 0? >
              |              /                \
              |            No                  Yes
              |             |                   |
              |             v                   v
              |    / Display invalid price /  / Choose order type /
              |             |                   |
              |             |                   v
              |             |             < Order type? >
              |             |             /      |      \
              |             |         Normal  Express  Other
              |             |            |       |       |  
              |             |            v       v       v
              |             |      [Final =  [Final =  / Display
              |             |        base]    base x    invalid type /
              |             |                  1.25]      |
              |             |            \       /       |
              |             |             v     v        |
              |             |       [Mark order active]  |
              |             |                |           |
              |             |                v           |
              |             |       / Display final price /
              |             |                |           |
              +-------------+----------------+-----------+
                                           |
                                           v
                                  (RETURN TO MENU)
```

  ## 3. Scenario 2 — Complete Order and Record Revenue

```text
                  (START)
                     |
                     v
            < Is there an active order? >
                 /                 \
               No                   Yes
                |                     |
                v                     v
 / Display "No active order" /  / Display amount due /
                |                     |
                |                     v
                |               / Enter payment /
                |                     |
                |                     v
                |        < Is payment enough? >
                |              /             \
                |            No               Yes
                |             |                 |
                |             v                 v
                |   / Display insufficient /  [Calculate change]
                |          payment              |
                |             |                 v
                |             |          / Display change /
                |             |                 |
                |             |                 v
                |             |       [Add price to revenue]
                |             |                 |
                |             |                 v
                |             |       [Add 1 completed order]
                |             |                 |
                |             |                 v
                |             |        [Close active order]
                |             |                 |
                +-------------+-----------------+
                              |
                              v
                     (RETURN TO MENU)
```
