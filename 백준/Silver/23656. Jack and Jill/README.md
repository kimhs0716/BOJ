# [Silver II] Jack and Jill - 23656 

[문제 링크](https://acmicpc.net/problem/23656) 

### 성능 요약

메모리: 22912 KB, 시간: 6 ms, 언어: C++20

### 분류

이분 탐색, 그리디

### 제출 일자

2026년 12월 23일 08:00:30

### 문제 설명

<p><em>This is an interactive problem.</em></p>

<p>Jack and Jill play "guess the number". Initially, Jill has to choose a secret number: an integer from $1$ to $10^{9}$. After that, Jack asks questions in the form "is it the number $x$?" with some integer $x$ from $1$ to $10^{9}$. For each question, Jill has to answer either "yes", or "no, my number is greater", or "no, my number is less". The game ends when Jack correctly guesses the secret number, or after $100$ questions if it does not happen by then.</p>

<p>Despite Jack's best efforts, he was not able to guess the number in less than $30$ questions. He realized that Jill is cheating: instead of choosing a secret number in advance, she answers the questions in such a way that the game lasts long enough. Jack pondered: how does she do that?</p>

<p>This is an interactive problem: you play as Jill, and the jury plays as Jack. Your task is to answer the questions in such a way that Jack asks at least $30$ questions before the game ends. Keep in mind that your answers should not contradict each other: otherwise, Jack will immediately call you out on it!</p>

### 입력 

 Empty

### 출력 

 Empty

### 인터랙션 프로토콜

<p>The game consists of steps. Each step starts with the jury giving an integer $x$ ($1 \le x \le 10^{9}$) on a separate line: the number for which Jack asks "is $x$ the secret number?". In response, your solution must print one character on a separate line: "<code>=</code>" if Jill's reply is "yes", or "<code>&gt;</code>" if Jill's reply is "no, my number is greater", or "<code>&lt;</code>" if Jill's reply is "no, my number is less".</p>

<p>After printing the line with the character, flush the output buffer: this can be done by calling, for example, <code>fflush (stdout)</code> in C or C++, <code>System.out.flush ()</code> in Java, <code>flush (output)</code> in Pascal, or <code>sys.stdout.flush ()</code> in Python.</p>

<p>If Jill's answers contradict each other, or Jill answers "yes", or $100$ steps were made, the game finishes immediately, and your solution must terminate gracefully. Your solution passes a test if the answers were not contradictory and the number of steps was at least $30$.</p>

<p>Jack uses different playing strategies in different tests.</p>

