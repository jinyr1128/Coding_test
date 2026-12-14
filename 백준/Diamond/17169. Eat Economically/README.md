# [Diamond IV] Eat Economically - 17169 

[문제 링크](https://acmicpc.net/problem/17169) 

### 성능 요약

메모리: 28576 KB, 시간: 320 ms, 언어: C++17, 점수: 100점

### 분류

자료 구조, 유량, 그래프, 그리디, 최소 비용 최대 유량, 우선순위 큐

### 제출 일자

2026년 12월 14일 10:27:44

### 문제 설명

<p>Ho has arrived in a secret place for her secret business trip. She knows her trip will take at most $N$ days or shorter but doesn't know the exact number of days she'll be there. So, <strong>the perfectionist</strong>&nbsp;Ho wants to make the daily meal lists for every possible trip length, $1$ day to $N$ days.</p>

<p>There is the only food court that offers exactly $2N$ kinds of menus (by accident) in this secret place. The food court opens only lunch time and dinner time, and oddly, the prices of lunch and dinner for the same menu can be different.</p>

<p>She will eat exactly one menu per lunch and dinner respectively and never eat the same menu for the entire of the trip. She never minds about which kind of menu will be her meal, the only important thing is the entire price of meals must be minimized.</p>

<p>Under these conditions, she can make her meal lists but realizes that writing every $N(N+1)$ menu is hard and tiresome. So, instead of making the meal lists, she calculates the minimized entire price for $i$ lunch menus and $i$ dinner menus where $i=1$ to $N$.</p>

<p>You, the big fan of Ho, has a supreme task. Print the $N$ prices she calculated.</p>

### 입력 

 <p>The first line contains an integer $N$.</p>

<p>In the next $2N$ lines, each line contains two integer $l, d$ denoting the prices of the menus when lunch and dinner respectively.</p>

### 출력 

 <p>Print $N$ lines. The $i$-th line ($1 \le i \le N$)&nbsp;should contain an integer denoting the minimized entire price for $i$ lunch menus and $i$ dinner menus.</p>

### 서브태스크 1 (16점)

<p>This subtask has an additional constraint.</p>

<ul>
<li>$N \le 100$</li>
</ul>

### 서브태스크 2 (33점)

<p>This subtask has an additional constraint.</p>

<ul>
<li>$N \le 10\,000$</li>
</ul>

### 서브태스크 3 (51점)

<p>This subtask has no additional constraints.</p>

