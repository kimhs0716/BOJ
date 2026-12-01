# [Gold II] 케이크 자르기 2 - 10714 

[문제 링크](https://acmicpc.net/problem/10714) 

### 성능 요약

메모리: 33620 KB, 시간: 114 ms, 언어: C++20, 점수: 100점

### 분류

다이나믹 프로그래밍

### 제출 일자

2026년 12월 02일 00:47:44

### 문제 설명

<p>JOI 군과 IOI 양은 쌍둥이 남매이다. JOI 군은 최근 과자 만들기에 푹 빠졌기 때문에, JOI 군은 오늘도 케이크를 만들어서 먹으려고 했지만, 막 구워진 참에 냄새를 맡고 온 IOI 양이 왔기 때문에 두 명이 케이크를 나누어 먹기로 했다.</p>

<p>케이크는 둥그런 모양을 하고 있다. 어느 점에서부터 직선으로 칼집을 넣어 케이크를 N 개의 조각으로 나눈 뒤, 각 조각마다 1부터 N 까지 반시계방향으로 번호를 매긴다. 즉,&nbsp;1 ≦ i ≦ N에 대해, i 번째 조각은 i - 1 번째와 i + 1 번째 조각과 인접해있다. (단, 0번째는 N 번째, N + 1 번째는 1번째로 간주한다). i 번째 조각의 크기는&nbsp;A<sub>i</sub> 이지만, 칼질이 서툴러&nbsp;A<sub>i</sub>가 모두 다른 값을 가지게 되었다.</p>

<p style="text-align: center;"><img alt="" src="https://acmicpc.net/upload/images3/cake.png" style="height:290px; text-align:center; width:298px"></p>

<p style="text-align: center;">그림 1 : 케이크의 예&nbsp;(N = 5, A<sub>1</sub> = 2, A<sub>2</sub> = 8, A<sub>3</sub> = 1, A<sub>4</sub> = 10, A<sub>5</sub> = 9)</p>

<p>이 N개를 JOI&nbsp;군과 IOI 양이 나누기로 하였다. 나누는 방법은 다음과 같다.</p>

<ol>
<li>먼저, JOI 군이 N 개의 조각 중 원하는 것 하나를 가져간다.</li>
<li>그 뒤, IOI 양으로부터 시작해 IOI 양과 JOI 군은 번갈아가며 남은 조각을 하나씩 가져간다. 단, 인접한 조각 중 하나 이상의 조각이 이미 선택된 경우에만 가져갈 수 있다. 가져갈 수 있는 조각이 여러 개 있을 때엔, IOI 양은 그 중 가장 큰 조각을 가져가고, JOI 군은 원하는 조각을 가져갈 수 있다.</li>
</ol>

<p>JOI 군은 자신이 가져온 조각들 크기의 합을 최대화하고 싶다.</p>

<p>케이크의 조각 수 N 과, N 개의 조각의 크기에 대한 정보가 주어질 때, JOI 군이 가져올 수 있는 조각들의 합계의 최대치를 구하는 프로그램을 작성하시오.</p>

### 입력 

 <p>표준입력으로부터 이하의 입력이 주어진다.</p>

<ul>
<li>첫 번째 줄에는 케이크가 N 개의 조각으로 나뉘어 있음을 나타내는 정수 N이 주어진다.</li>
<li>이어지는 N 열 중 i 열&nbsp;(1 ≦ i ≦ N) 에는 i 번째 조각의 크기를 나타내는&nbsp;정수&nbsp;A<sub>i</sub>가 적혀있다.</li>
</ul>

### 출력 

 <p>JOI 군이 가져올 수 있는 조각들의 합계의 최대치를 한 줄로 출력하시오.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>15</td><td class="subtask-body"><p>N ≦ 20</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>45</td><td class="subtask-body"><p>N ≦ 300</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>40</td><td class="subtask-body"><p>추가적인 제약 조건이 없다.</p>
</td></tr></tbody></table></div>

