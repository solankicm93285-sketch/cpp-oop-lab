# Society Register Lab: All Answers in One File

## 1 & 2. society_procedural.c
```c
#include <stdio.h>

#define N 5

/* All flat data lives in global arrays (no structures). */
int  flat_no[N]  = {101, 102, 103, 104, 105};
char owner[N][20] = {"Mehta", "Patel", "Shah", "Desai", "Joshi"};   /* no spaces */
int  due[N]      = {1200, 800, 2500, 500, 3000};                    /* monthly due in ₹, 500-3000 */

void show_all(void)
{
    printf("Flat  Owner       Due (₹)\n");
    for (int i = 0; i < N; i++)
        printf("%-5d %-11s %d\n", flat_no[i], owner[i], due[i]);
    printf("\n");
}

void pay_due(int index, int amount)
{
    if (index < 0 || index >= N) { printf("Invalid flat index\n"); return; }
    due[index] -= amount;
}

/* Takes NO parameters, yet can wipe every due: nothing protects the data. */
void bad_discount()
{
    for (int i = 0; i < N; i++)
        due[i] = 0;
}

int main(void)
{
    printf("== Initial register ==\n");
    show_all();

    pay_due(2, 500);                       /* legitimate change */
    printf("== After pay_due(2, 500) ==\n");
    show_all();

    bad_discount();                        /* illegitimate change #1 */
    printf("== After bad_discount() ==\n");
    show_all();

    due[3] = -999;                         /* illegitimate change #2, straight from main */
    printf("== After due[3] = -999 ==\n");
    show_all();
    return 0;
}
```

### Output (before and after both changes)
```
== Initial register ==
Flat  Owner       Due (₹)
101   Mehta       1200
102   Patel       800
103   Shah        2500
104   Desai       500
105   Joshi       3000

== After pay_due(2, 500) ==
Flat  Owner       Due (₹)
101   Mehta       1200
102   Patel       800
103   Shah        2000
104   Desai       500
105   Joshi       3000

== After bad_discount() ==
Flat  Owner       Due (₹)
101   Mehta       0
102   Patel       0
103   Shah        0
104   Desai       0
105   Joshi       0

== After due[3] = -999 ==
Flat  Owner       Due (₹)
101   Mehta       0
102   Patel       0
103   Shah        0
104   Desai       -999
105   Joshi       0

```
Nothing protects the data: bad_discount() takes no parameters, and main sets due[3] = -999, and both work.

### Flowchart of main()
```mermaid
flowchart TD
    A([Start main]) --> B[show_all: initial register]
    B --> C["pay_due(2, 500)"]
    C --> D[show_all]
    D --> E["bad_discount(): every due = 0"]
    E --> F[show_all]
    F --> G["due[3] = -999 directly in main"]
    G --> H[show_all]
    H --> I([End])
```

## 3. procedural_vs_object.drawio (text version of the diagram)
```
LEFT: PROCEDURAL                              RIGHT: OBJECT-ORIENTED
                                              +-----------+ +-----------+ +-----------+
 show_all() ------- show_all -----+           | Flat 101  | | Flat 102  | | Flat 103  |
 pay_due() ------- pay_due ------>+--> GLOBAL | data:     | | data:     | | data:     |
 bad_discount() -- bad_discount ->|   ARRAYS  | flatNo    | | flatNo    | | flatNo    |
 main() ---------- main(-999) ---+   flat_no[] | owner     | | owner     | | owner     |
                                     owner[][] | due(priv) | | due(priv) | | due(priv) |
                                     due[]     | pay_due() | | pay_due() | | pay_due() |
                                              | show()    | | show()    | | show()    |
                                              +-----------+ +-----------+ +-----------+
                                              +-----------+ +-----------+
                                              | Flat 104  | | Flat 105  |
                                              +-----------+ +-----------+
```
The editable diagram is in the separate file procedural_vs_object.drawio (open it at app.diagrams.net, File > Open from > Device).

## 4. class_plan.txt
```
CLASS PLAN: Flat  (one object per flat; replaces the C file society_procedural.c)

DATA MEMBERS (all private)
  int         flatNo;   // flat number
  std::string owner;    // owner name (no spaces)
  int         due;      // monthly maintenance due in rupees, 500-3000

MEMBER FUNCTIONS
  Flat(int no, std::string name, int dueAmt)  // constructor, no return type; validates 500-3000
  void show() const;                          // print this flat's row
  bool pay_due(int amount);                   // reduces due; returns false if amount invalid
  int  getDue() const;                        // read-only access to due

MAPPING: every global array and function in society_procedural.c, once each
  global array flat_no[N]   -> data member Flat::flatNo (int)
  global array owner[N][20] -> data member Flat::owner (std::string)
  global array due[N]       -> data member Flat::due (int, private)
  function show_all()       -> Flat::show() called on each Flat (loop lives in main / a vector<Flat>)
  function pay_due(index,amount) -> Flat::pay_due(int amount); the index becomes the object itself
  function bad_discount()   -> REMOVED: no member sets due to 0 for all; private due blocks it
                               (a validated Flat::pay_due is the only way to lower due)
  function main()           -> main(): creates 5 Flat objects, calls show() and pay_due()
  (the line due[3] = -999 in main is blocked: due is private, direct access won't compile)
```

### GitHub push commands
```bash
mkdir cpp-oop-lab && mv society_register cpp-oop-lab/ && cd cpp-oop-lab
git init && git add . && git commit -m "Add society_register lab"
gh repo create cpp-oop-lab --public --source=. --push
```
