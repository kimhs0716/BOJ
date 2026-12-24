# [Gold IV] Even and Odd Combinations - 25672 

[문제 링크](https://acmicpc.net/problem/25672) 

### 성능 요약

메모리: 4448 KB, 시간: 11 ms, 언어: C++20

### 분류

애드 혹, 해 구성하기

### 제출 일자

2026년 12월 25일 00:14:01

### 문제 설명

<p>Let a <em>$k$-combination out of $n$</em> be a $k$-element subset of the $n$-element set $\{1, 2, \ldots, n\}$. To denote a combination, list its elements in ascending order. For example, $2$-combinations out of $3$ look as follows: $\{1, 2\}$, $\{1, 3\}$, $\{2, 3\}$.</p>

<p>Let a combination be <em>even</em> if the number of its elements is an even number, and <em>odd</em> otherwise. For a fixed $n &gt; 0$, consider two sets: $A_n$, the set of all even combinations out of $n$, and $B_n$, the set of all odd combinations out of $n$. It can be shown that $A_n$ and $B_n$ contain the same number of combinations.</p>

<p>For each $n = 1, 2, \ldots, 50$, your task is as follows. Construct any bijection (a one-to-one correspondence) between the sets $A_n$ and $B_n$. After that, given an element of one of these sets, print the corresponding element of the other set.</p>

### 입력 

 Empty

### 출력 

 Empty

### 인터랙션

<p>To check that you indeed constructed a bijection, in this problem, your solution will be run twice on each test. Each line of input is terminated by an end-of-line character.</p>

### 첫 번째 실행

<p>During the first run, the first line contains an integer $t$, the number of test cases ($1 \le t \le 1000$). Then follow their descriptions.</p>

<p>Each test case denotes a combination and is given on two input lines. The first of these lines contains two space-separated integers $n$ and $k$ ($1 \le n \le 50$, $0 \le k \le n$). The second one contains $k$ space-separated integers $a_1, a_2, \ldots, a_k$, the elements of the combination ($1 \le a_1 &lt; a_2 &lt; \ldots &lt; a_k \le n$). If $k = 0$, the second line is empty.</p>

<p>For each test case, print the corresponding combination from the other set. Output format for combinations is exactly the same as input format. The printed combination must have the same $n$ as the given one, and $k$ must have different parity. There are no other restrictions on the correspondence.</p>

### 두 번째 실행

<p>During the second run, the input format is exactly the same as during the first run. However, in each test case, the given combination is not the initial one, but instead the one printed during the first run.</p>

<p>For each test case, as during the first run, print the corresponding combination from the other set. Output format for combinations is exactly the same as input format. As the correspondence must be a bijection, the combination printed during the second run must be the same as the one given during the first run. This is what the jury program will check.</p>

### 예제

<p>For each test, the input during the second run depends on the solution's output during the first run.</p>

<p>Below we show two runs of a certain solution on the first test.</p>

