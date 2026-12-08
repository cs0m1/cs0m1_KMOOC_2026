# Szerszámos táska: a 28 LeetCode feladat C-ben

K-MOOC, *A szerszámos táska: feladatok tárháza* (course 220). Minden fejezetben van egy vagy több „Feladat:” kvíz
(és két „Számonkérés:”). Mindegyik egy LeetCode feladat. **Határidő: 2026. dec. 11. 23:59** (utána nem fogad).

## Így kell leadni (a kvíz leírása szerint)

1. Nyisd meg a feladatot a LeetCode-on (a táblázat linkje), a nyelvnél válaszd a **C**-t.
2. Másold be a megoldásfájl tartalmát a szerkesztőbe, a LeetCode sablonja helyére. Láncolt listás és fás
   feladatnál a `struct ListNode` / `struct TreeNode` definícióját a LeetCode adja, ezért az a fájlban csak
   megjegyzésként szerepel. Így bemásolva sem lesz kétszer definiálva.
3. **Submit**, és várd meg az **Accepted** jelzést.
4. A beküldés oldalán: **Solution / Share my solution**. Tedd közzé, majd másold ki a megoldás URL-jét.
5. A K-MOOC kvízben (a táblázat „Kvíz” linkje): **Attempt quiz**, illesztd be az URL-t, és add be.

A kvízek pontozása a „legmagasabb pontszám”, tehát egy rossz beadás sem végzetes.

## A feladatok

| # | Fejezet | Feladat | LeetCode | Kvíz | Megoldás | Ötlet | Idő |
|---|---|---|---|---|---|---|---|
| 01 | 1. Algoritmusok műveletigénye | Three Divisors | [1952](https://leetcode.com/problems/three-divisors/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17396) | `01_three_divisors.c` | osztók párban, √n-ig | O(√n) |
| 02 | 2. Struktúra | Majority Element | [169](https://leetcode.com/problems/majority-element/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17405) | `02_majority_element.c` | Boyer-Moore szavazás | O(n) |
| 03 | 3. Tömb | Add Binary | [67](https://leetcode.com/problems/add-binary/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17414) | `03_add_binary.c` | írásbeli összeadás hátulról, átvitellel | O(n) |
| 04 | 3. Tömb | Contains Duplicate | [217](https://leetcode.com/problems/contains-duplicate/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17415) | `04_contains_duplicate.c` | hasítótábla nyílt címzéssel: ami már bent van, az az ismétlődés | O(n) várhatóan |
| 05 | 4. Verem | Baseball Game | [682](https://leetcode.com/problems/baseball-game/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17424) | `05_baseball_game.c` | verem: szám/+/D/C | O(n) |
| 06 | 4. Verem | Valid Parentheses | [20](https://leetcode.com/problems/valid-parentheses/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17425) | `06_valid_parentheses.c` | verem: nyitó push, csukó a párját várja | O(n) |
| 07 | 5. Sor | Design Circular Queue | [622](https://leetcode.com/problems/design-circular-queue/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17436) | `07_design_circular_queue.c` | a kurzus körkörös sora (front = rear = -1) | O(1) / művelet |
| 08 | 5. Sor | Students Unable to Eat Lunch | [1700](https://leetcode.com/problems/number-of-students-unable-to-eat-lunch/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17437) | `08_students_unable_to_eat_lunch.c` | a sor körbeforog, így elég megszámolni, hányan kérnek 0-t és 1-et | O(n), O(1) memória |
| 09 | 6. Láncolt lista | Merge Two Sorted Lists | [21](https://leetcode.com/problems/merge-two-sorted-lists/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17451) | `09_merge_two_sorted_lists.c` | strázsa fejelem, átfűzés | O(n + m) |
| 10 | 6. Láncolt lista | Palindrome Linked List | [234](https://leetcode.com/problems/palindrome-linked-list/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17452) | `10_palindrome_linked_list.c` | a második fél megfordítása, összevetés, majd visszafordítás | O(n), O(1) memória |
| 11 | 6. Láncolt lista | Convert Binary Number in a Linked List to Integer | [1290](https://leetcode.com/problems/convert-binary-number-in-a-linked-list-to-integer/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17453) | `11_binary_linked_list_to_integer.c` | érték = érték · 2 + bit | O(n) |
| 12 | 6. Láncolt lista | Design Authentication Manager | [1797](https://leetcode.com/problems/design-authentication-manager/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17454) | `12_design_authentication_manager.c` | tokenek láncolt listában, a lejártak törlése | O(n) / művelet |
| 13 | 7. Számonkérő I. | Remove Outermost Parentheses | [1021](https://leetcode.com/problems/remove-outermost-parentheses/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17464) | `13_remove_outermost_parentheses.c` | mélységszámláló (a verem mérete) | O(n) |
| 14 | 8. Bináris fa | Binary Tree Inorder Traversal | [94](https://leetcode.com/problems/binary-tree-inorder-traversal/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17470) | `14_binary_tree_inorder.c` | rekurzió: bal, gyökér, jobb | O(n) |
| 15 | 8. Bináris fa | Binary Tree Preorder Traversal | [144](https://leetcode.com/problems/binary-tree-preorder-traversal/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17471) | `15_binary_tree_preorder.c` | rekurzió: gyökér, bal, jobb | O(n) |
| 16 | 8. Bináris fa | Binary Tree Postorder Traversal | [145](https://leetcode.com/problems/binary-tree-postorder-traversal/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17472) | `16_binary_tree_postorder.c` | rekurzió: bal, jobb, gyökér | O(n) |
| 17 | 8. Bináris fa | Sum of Left Leaves | [404](https://leetcode.com/problems/sum-of-left-leaves/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17473) | `17_sum_of_left_leaves.c` | rekurzió „bal gyerek-e” jelzővel | O(n) |
| 18 | 9. Bináris keresőfa | Convert Sorted Array to Binary Search Tree | [108](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17481) | `18_sorted_array_to_bst.c` | a közép a gyökér, rekurzívan | O(n) |
| 19 | 9. Bináris keresőfa | Search in a Binary Search Tree | [700](https://leetcode.com/problems/search-in-a-binary-search-tree/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17482) | `19_search_in_bst.c` | kisebb: balra, nagyobb: jobbra | O(h) |
| 20 | 10. Hasítás (statikus) | Keyboard Row | [500](https://leetcode.com/problems/keyboard-row/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17491) | `20_keyboard_row.c` | betű → sor közvetlen címzéssel | O(összes betű) |
| 21 | 11. Hasítás (dinamikus) | Design HashMap | [706](https://leetcode.com/problems/design-hashmap/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17500) | `21_design_hashmap.c` | 1009 vödör, láncolás | O(1) átlagosan |
| 22 | 12. Keresés | Binary Search | [704](https://leetcode.com/problems/binary-search/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17506) | `22_binary_search.c` | felezéses keresés | O(log n) |
| 23 | 13. Rendezés | Merge Sorted Array | [88](https://leetcode.com/problems/merge-sorted-array/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17512) | `23_merge_sorted_array.c` | összefésülés hátulról | O(m + n) |
| 24 | 13. Rendezés | Sort Array By Parity | [905](https://leetcode.com/problems/sort-array-by-parity/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17513) | `24_sort_array_by_parity.c` | páros elölről, páratlan hátulról | O(n) |
| 25 | 13. Rendezés | Height Checker | [1051](https://leetcode.com/problems/height-checker/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17514) | `25_height_checker.c` | leszámláló rendezés (1..100) | O(n) |
| 26 | 13. Rendezés | Sort an Array | [912](https://leetcode.com/problems/sort-an-array/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17515) | `26_sort_an_array.c` | leszámláló rendezés (az értékek −5·10⁴..5·10⁴) | O(n + k), k ≤ 10⁵ + 1 |
| 27 | 14. Adattömörítés | Number of Recent Calls | [933](https://leetcode.com/problems/number-of-recent-calls/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17521) | `27_number_of_recent_calls.c` | egyszerű sor, a régiek kiléptetése | O(1) átlagosan |
| 28 | 15. Számonkérő II. | Destination City | [1436](https://leetcode.com/problems/destination-city/) | [kvíz](https://kmooc.uni-obuda.hu/mod/quiz/view.php?id=17525) | `28_destination_city.c` | az a város, ahonnan nem indul út | O(n²), n ≤ 100 |

## Tesztelés

```sh
make test     # mind a 28 megoldás lefordul és lefut a saját tesztjein
```

Minden megoldáshoz van egy teszt (`tests/tNN.c`): a LeetCode példái, a határesetek (üres lista vagy fa, egy elem,
a legnagyobb méret), és ahol lehet, összevetés egy egyszerű, biztosan jó változattal több ezer véletlen bemeneten.
A tesztek `-Wall -Wextra -pedantic` mellett, UB- és határellenőrzéssel (`-fsanitize=undefined,bounds-strict`)
fordulnak. A `tests/leakcheck.c` minden `malloc`/`free` hívást számol, és hibát jelez, ha a végén marad
felszabadítatlan memória. Jelenleg: **28/28 átment**, kb. 370 000 ellenőrzés, 0 figyelmeztetés.

A bemásolandó fájlok önmagukban is lefordulnak (0 figyelmeztetés), a listás és fás feladatok a LeetCode
struktúra-definíciójával együtt.

## Mire figyelj a LeetCode C-s feladatainál

- **„The returned array must be malloced”:** a visszaadott tömböt `malloc`-kal kell foglalni, és a `*returnSize`-ba
  be kell írni a hosszát. Lokális tömböt visszaadni hiba.
- **Design feladatok** (`MyCircularQueue`, `AuthenticationManager`, `MyHashMap`, `RecentCounter`): a struktúrát te
  definiálod, a `…Create` foglalja, a `…Free` szabadít fel mindent (a láncolt elemeket is).
- **Túlcsordulás:** a felezésnél `low + (high - low) / 2`, a `qsort` összehasonlítójában `(a > b) - (a < b)`
  (az `a - b` túlcsordulhat).
- **Sort an Array:** a beépített `qsort` nem ér (a feladat tiltja), a sima gyorsrendezés pedig a sok egyforma
  elemet tartalmazó teszteken O(n²)-re lassul. Az összefésülő rendezés mindig O(n log n). Itt az értékek kis
  tartományba esnek (−5·10⁴..5·10⁴), ezért a leszámláló rendezés még gyorsabb: O(n + k), összehasonlítás nélkül.

