# [Silver III] Guess the number - 19554 

[문제 링크](https://acmicpc.net/problem/19554) 

### 성능 요약

메모리: 6368 KB, 시간: 3 ms, 언어: C++20, 점수: 100점

### 분류

이분 탐색

### 제출 일자

2026년 12월 23일 14:12:39

### 문제 설명

<p>Write a program that guesses an integer X in the range 1, . . . , N.</p>

### 입력 

 Empty

### 출력 

 Empty

### 프로토콜

<p>This is an interactive task. When your program starts, the first line of input contains the integer N (1 ≤ N ≤ 10<sup>9</sup>). The value of X is kept secret by the grading system.</p>

<p>Then your program can issue queries by writing them to the output in the form “? P”, where P is an integer (1 ≤ P ≤ N). The grading system writes the response in the next line of the input. The response is −1 if P &lt; X, 0 if P = X, and 1 if P &gt; X. Your program may issue at most 50 queries in each test case.</p>

<p>When your program wants to guess the number X, it should output “= X” (1 ≤ X ≤ N) and terminate. The grading system will not respond to this output and will not accept further queries after that.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>29</td><td class="subtask-body"><p>1 ≤ N ≤ 50</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>71</td><td class="subtask-body"><p>No further constraints</p>
</td></tr></tbody></table></div>

