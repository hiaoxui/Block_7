# Block 7

Block 7 is a card game. An AI is implemented here. You can refer to my report for more details.

Expert is the default AI difficulty. It samples possible opponent hands from
the unseen cards and simulates each legal move to the end of the deal. The
Settings menu also offers the original Simple, Middle, Hard, and Hell levels.

Run the AI rules test from the repository root.

```sh
g++ -std=c++17 Block7/tests/expertai_test.cpp Block7/expertai.cpp -o /tmp/block7-ai-test
/tmp/block7-ai-test
```

