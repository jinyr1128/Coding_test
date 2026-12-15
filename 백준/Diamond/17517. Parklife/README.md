# [Diamond IV] Parklife - 17517 

[문제 링크](https://acmicpc.net/problem/17517) 

### 성능 요약

메모리: 22724 KB, 시간: 170 ms, 언어: C++17

### 분류

다이나믹 프로그래밍, 자료 구조, 우선순위 큐, 작은 집합에서 큰 집합으로 합치는 테크닉, 트리, 트리DP

### 제출 일자

2026년 12월 15일 11:35:23

### 문제 설명

<p style="text-align: center;"><img alt="" height="75%" src="https://upload.acmicpc.net/e7c14ed6-25a3-4970-ba93-eeebb847eb42/-/preview/" width="75%"></p>

<p style="text-align: center;"><em>Figure 1. Gapcheon and an Expo bridge in a cloudy day</em></p>

<p><em>Gapcheon</em>&nbsp;is a stream that flows through the <em>Daedeok Innopolis</em>: A research district in Daejeon which includes KAIST, Expo Science Park, National Science Museum, among many others. The waterfront of Gapcheon is used as a park, which is a facility for leisure and recreation.&nbsp;</p>

<p>In this problem, we model the Gapcheon as a slightly curved arc. In the arc, there are exactly $10^6$ points marked by each centimeter. In Gapcheon, there are $N$ bridges that connect two distinct points in the arc in a straight line segment. Such a line segment may touch other segments in an endpoint but never crosses them otherwise. For each pair of points, there exists at most one bridge that directly connects those two points.</p>

<p style="text-align: center;"><img alt="" height="75%" src="https://upload.acmicpc.net/4e28b229-2799-4f2b-804b-13f76e5c5918/-/preview/" width="75%"></p>

<p style="text-align: center;"><em>Figure 2. $x, y, z$ are bridges that do not cross but only touch each other in an endpoint. This can be a possible input instance. Points with number $8 \ldots 10^6$ are omitted for brevity.</em></p>

<p style="text-align: center;"><img alt="" height="75%" src="https://upload.acmicpc.net/0b13e02b-5a02-4d95-9b2a-e91254eedb6c/-/preview/" width="75%"><br>
<em>Figure 3. $x, y$ are bridges that cross each other. This is not a possible input instance. Points with number $8 \ldots 10^6$ are omitted for brevity.</em></p>

<p>The city council is planning to place some lights in the bridges, to make Gapcheon as a more enjoyable place in the night. For each bridge, the city council calculated the aesthetical value if the lights are installed in these bridges. These value can be represented as a positive integer.&nbsp;</p>

<p>However, too many lightings will annoy the residents at midnight. To address this issue, the council decided to make some regulations: for every arc between two adjacent points, there should be at most $k$ lighted bridges visible from there. We call a line segment <strong>visible</strong>&nbsp;from an arc connecting $i, i+1$, when one endpoint of the segment has an index at most $i$, and another endpoint of the segment has an index at least $i+1$.</p>

<p>The city council wants to consider the tradeoff between light pollution and the night view, so you should provide the maximum possible sum of aesthetical value, for all integers $1 \le k \le N$.</p>

### 입력 

 <p>The first line contains an integer $N$. ($1 \le N \le 250\,000$)</p>

<p>The next $N$ lines contain three integers $S_i, E_i, V_i$, which denotes there is a straight line bridge connecting points $S_i, E_i$, and having aesthetic value $V_i$. ($1 \le S_i &lt; E_i \le 10^6, 1 \le V_i \le 10^9$).</p>

<p>It's guaranteed that no lines connect the same pair of points, and no two different line segments cross.</p>

### 출력 

 <p>Print $N$ integers separated by a space. The $i$-th integer ($1 \le i \le N$) should be the answer if $k = i$.&nbsp;</p>

