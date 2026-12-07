# [Ruby V] Keys - 22024 

[문제 링크](https://acmicpc.net/problem/22024) 

### 성능 요약

메모리: 68204 KB, 시간: 594 ms, 언어: C++17, 점수: 100점

### 분류

자료 구조, 분리 집합, 그래프, 그래프 탐색, 강한 연결 요소, 작은 집합에서 큰 집합으로 합치는 테크닉

### 제출 일자

2026년 12월 07일 13:57:36

### 문제 설명

<p>Timothy the architect has designed a new escape game. In this game, there are $n$ rooms numbered from $0$ to $n - 1$. Initially, each room contains exactly one key. Each key has a type, which is an integer between $0$ and $n - 1$, inclusive. The type of the key in room $i$ ($0 \le i \le n - 1$) is $r[i]$. Note that multiple rooms may contain keys of the same type, i.e., the values $r[i]$ are not necessarily distinct.</p>

<p>There are also $m$ <strong>bidirectional</strong> connectors in the game, numbered from $0$ to $m - 1$. Connector $j$ ($0 \le j \le m - 1$) connects a pair of different rooms $u[j]$ and $v[j]$. A pair of rooms can be connected by multiple connectors.</p>

<p>The game is played by a single player who collects the keys and moves between the rooms by traversing the connectors. We say that the player <strong>traverses</strong> connector $j$ when they use this connector to move from room $u[j]$ to room $v[j]$, or vice versa. The player can only traverse connector $j$ if they have collected a key of type $c[j]$ before.</p>

<p>At any point during the game, the player is in some room $x$ and can perform two types of actions:</p>

<ul>
<li>collect the key in room $x$, whose type is $r[x]$ (unless they have collected it already),</li>
<li>traverse a connector $j$, where either $u[j] = x$ or $v[j] = x$, if the player has collected a key of type $c[j]$ beforehand. Note that the player <strong>never</strong> discards a key they have collected.</li>
</ul>

<p>The player <strong>starts</strong> the game in some room $s$ not carrying any keys. A room $t$ is <strong>reachable</strong> from a room $s$, if the player who starts the game in room $s$ can perform some sequence of actions described above, and reach room $t$.</p>

<p>For each room $i$ ($0 \le i \le&nbsp;n - 1$), denote the number of rooms reachable from room $i$ as $p[i]$. Timothy would like to know the set of indices $i$ that attain the minimum value of $p[i]$ across $0 \le i \le n - 1$.</p>

### 입력 

 Empty

### 출력 

 Empty

### 구현

<p>You are to implement the following procedure:</p>

<pre>int[] find_reachable(int[] r, int[] u, int[] v, int[] c)</pre>

<ul>
<li>$r$: an array of length $n$. For each $i$ ($0 \le i \le n - 1$), the key in room $i$ is of type $r[i]$.</li>
<li>$u$, $v$: two arrays of length $m$. For each $j$ ($0 \le j \le m - 1$), connector $j$ connects rooms $u[j]$ and $v[j]$.</li>
<li>$c$: an array of length $m$. For each $j$ ($0 \le j \le m - 1$), the type of key needed to traverse connector $j$ is $c[j]$.</li>
<li>This procedure should return an array $a$ of length $n$. For each $0 \le i \le n - 1$, the value of $a[i]$ should be $1$ if for every $j$ such that $0 \le j \le n - 1$, $p[i] \le p[j]$. Otherwise, the value of $a[i]$ should be $0$.</li>
</ul>

### 예제 1

<p>Consider the following call:</p>

<pre>find_reachable([0, 1, 1, 2],
               [0, 0, 1, 1, 3], [1, 2, 2, 3, 1], [0, 0, 1, 0, 2])</pre>

<p>If the player starts the game in room $0$, they can perform the following sequence of actions:</p>

<table class="table table-bordered th-center table-center-40">
<thead>
<tr>
<th>Current room</th>
<th>Action</th>
</tr>
</thead>
<tbody>
<tr>
<td>$0$</td>
<td>Collect key of type $0$</td>
</tr>
<tr>
<td>$0$</td>
<td>Traverse connector $0$ to room $1$</td>
</tr>
<tr>
<td>$1$</td>
<td>Collect key of type $1$</td>
</tr>
<tr>
<td>$1$</td>
<td>Traverse connector $2$ to room $2$</td>
</tr>
<tr>
<td>$2$</td>
<td>Traverse connector $2$ to room $1$</td>
</tr>
<tr>
<td>$1$</td>
<td>Traverse connector $3$ to room $3$</td>
</tr>
</tbody>
</table>

<p>Hence room $3$ is reachable from room $0$. Similarly, we can construct sequences showing that all rooms are reachable from room $0$, which implies $p[0] = 4$. The table below shows the reachable rooms for all starting rooms:</p>

<table class="table table-bordered th-center table-center-40">
<thead>
<tr>
<th>Starting room $i$</th>
<th>Reachable rooms</th>
<th>$p[i]$</th>
</tr>
</thead>
<tbody>
<tr>
<td>$0$</td>
<td>$[0, 1, 2, 3]$</td>
<td>$4$</td>
</tr>
<tr>
<td>$1$</td>
<td>$[1, 2]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$2$</td>
<td>$[1, 2]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$3$</td>
<td>$[1, 2, 3]$</td>
<td>$3$</td>
</tr>
</tbody>
</table>

<p>The smallest value of $p[i]$ across all rooms is $2$, and this is attained for $i = 1$ or $i = 2$. Therefore, this procedure should return $[0, 1, 1, 0]$.</p>

### 예제 2

<pre>find_reachable([0, 1, 1, 2, 2, 1, 2],
&nbsp;              [0, 0, 1, 1, 2, 3, 3, 4, 4, 5],
&nbsp;              [1, 2, 2, 3, 3, 4, 5, 5, 6, 6],
&nbsp;              [0, 0, 1, 0, 0, 1, 2, 0, 2, 1])</pre>

<p>The table below shows the reachable rooms:</p>

<table class="table table-bordered th-center table-center-40">
<thead>
<tr>
<th>Starting room $i$</th>
<th>Reachable rooms</th>
<th>$p[i]$</th>
</tr>
</thead>
<tbody>
<tr>
<td>$0$</td>
<td>$0, 1, 2, 3, 4, 5, 6]$</td>
<td>$7$</td>
</tr>
<tr>
<td>$1$</td>
<td>$[1, 2]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$2$</td>
<td>$[1, 2]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$3$</td>
<td>$[3, 4, 5, 6]$</td>
<td>$4$</td>
</tr>
<tr>
<td>$4$</td>
<td>$[4, 6]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$5$</td>
<td>$[3, 4, 5, 6]$</td>
<td>$4$</td>
</tr>
<tr>
<td>$6$</td>
<td>$[4, 6]$</td>
<td>$2$</td>
</tr>
</tbody>
</table>

<p>The smallest value of $p[i]$ across all rooms is $2$, and this is attained for $i \in \{1, 2, 4, 6\}$. Therefore, this procedure should return $[0, 1, 1, 0, 1, 0, 1]$.</p>

### 예제 3

<pre>find_reachable([0, 0, 0], [0], [1], [0])</pre>

<p>The table below shows the reachable rooms:</p>

<table class="table table-bordered th-center table-center-40">
<thead>
<tr>
<th>Starting room $i$</th>
<th>Reachable rooms</th>
<th>$p[i]$</th>
</tr>
</thead>
<tbody>
<tr>
<td>$0$</td>
<td>$[0, 1]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$1$</td>
<td>$[0, 1]$</td>
<td>$2$</td>
</tr>
<tr>
<td>$2$</td>
<td>$[2]$</td>
<td>$1$</td>
</tr>
</tbody>
</table>

<p>The smallest value of $p[i]$ across all rooms is $1$, and this is attained when $i = 2$. Therefore, this procedure should return $[0, 0, 1]$.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>9</td><td class="subtask-body"><p>$c[j] = 0$ for all $0 \le j \le m - 1$ and $n, m \le 200$</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>11</td><td class="subtask-body"><p>$n, m \le 200$</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>17</td><td class="subtask-body"><p>$n, m \le 2000$</p>
</td></tr><tr data-subtask-id="4"><td>4</td><td>30</td><td class="subtask-body"><p>$c[j] \le 29$ (for all $0 \le j \le m - 1$) and $r[i] \le 29$ (for all $0 \le i \le n - 1$)</p>
</td></tr><tr data-subtask-id="5"><td>5</td><td>33</td><td class="subtask-body"><p>No additional constraints.</p>
</td></tr></tbody></table></div>

### 샘플 그레이더

<p>The sample grader reads the input in the following format:</p>

<ul>
<li>line $1$: $n$ $m$</li>
<li>line $2$: $r[0]$ $r[1]$ $\cdots$ $r[n - 1]$</li>
<li>line $3 + j$ ($0 \le j \le m - 1$): $u[j]$ $v[j]$ $c[j]$</li>
</ul>

<p>The sample grader prints the return value of find_reachable in the following format:</p>

<ul>
<li>line 1: $a[0]$ $a[1]$ $\cdots$ $a[n - 1]$</li>
</ul>

### 첨부

<ul>
<li><a href="https://upload.acmicpc.net/1a94fa8f-dc78-4dd9-89dd-c99cf678228d/">keys.zip</a></li>
</ul>

