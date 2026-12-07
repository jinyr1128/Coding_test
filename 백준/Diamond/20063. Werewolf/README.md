# [Diamond II] Werewolf - 20063 

[문제 링크](https://acmicpc.net/problem/20063) 

### 성능 요약

메모리: 39036 KB, 시간: 132 ms, 언어: C++17, 점수: 100점

### 분류

자료 구조, 분리 집합, 오일러 경로 테크닉, 세그먼트 트리, 정렬, 희소 배열, 스위핑, 트리

### 제출 일자

2026년 12월 07일 13:38:45

### 문제 설명

<p>There are <em>N</em> cities and <em>M</em> roads in Ibaraki Prefecture, Japan. Cities are numbered from 0 through <em>N</em> - 1 in the increasing order of their population. Each road connects a pair of distinct cities, and can be traveled in both directions. You can travel from any city to any other city by using one or more of these roads.</p>

<p>You planned <em>Q</em> trips, numbered from 0 through <em>Q</em> - 1. The trip i (0 ≤ <em>i</em> ≤ <em>Q</em> - 1) is to travel from the city <em>S<sub>i</sub></em> to the city <em>E<sub>i</sub></em>.</p>

<p>You are a werewolf. You have two forms: <strong>human form</strong> and <strong>wolf form</strong>. At the beginning of each trip you are in human form. At the end of each trip, you must be in wolf form. During the trip you have to <strong>transform</strong> (change from human form to wolf form) exactly once. You can transform only when you are in some city (possibly <em>S<sub>i</sub></em> or <em>E<sub>i</sub></em>).</p>

<p>Living as a werewolf is not easy. You must avoid low-populated cities when you are in human form, and avoid highly-populated cities when you are in wolf form. For each trip i (0 ≤ <em>i</em> ≤ <em>Q</em> - 1), there are two thresholds <em>L<sub>i</sub></em> and <em>R<sub>i</sub></em> (0 ≤ <em>L<sub>i</sub></em> ≤ <em>R<sub>i</sub></em> ≤ <em>N</em> - 1) that indicate which cities must be avoided. More specifically, you must avoid the cities 0, 1, ..., <em>L<sub>i</sub></em> - 1 when you are in human form, and must avoid the cities <em>R<sub>i</sub></em> + 1, <em>R<sub>i</sub></em> + 2, ..., <em>N</em> - 1&nbsp;when you are in wolf form. This means in the trip <em>i</em>, you can only transform in one of the cities <em>L<sub>i</sub></em>, <em>L<sub>i</sub></em> + 1, ..., <em>R<sub>i</sub></em>.</p>

<p>Your task is to determine, for each trip, whether it is possible to travel from the city <em>S<sub>i</sub></em> to the city <em>E<sub>i</sub></em> in a way that satisfies the aforementioned constraints. The route you take can have an arbitrary length.</p>

### 입력 

 Empty

### 출력 

 Empty

### 구현

<p>You should implement the following function:</p>

<pre>int[] check_validity(int N, int[] X, int[] Y, int[] S, int[] E, int[] L, int[] R)</pre>

<ul>
<li><code>N</code>: the number of cities.</li>
<li><code>X</code> and <code>Y</code>: arrays of length <em>M</em>. For each <em>j</em> (0 ≤ <em>j</em> ≤ <em>M</em> - 1), the city <code>X[j]</code> is directly connected to the city <code>X[j]</code> by a road.</li>
<li><code>S</code>, <code>E</code>, <code>L</code>, and <code>R</code>: arrays of length <em>Q</em>, representing the trips.</li>
</ul>

<p>Note that the values of <em>M</em> and <em>Q</em> are the lengths of the arrays, and can be obtained as indicated in the implementation notice.</p>

<p>The function <code>check_validity</code> is called exactly once for each test case. This function should return an array <em>A</em> of integers of length <em>Q</em>. The value of <em>A<sub>i</sub></em> (0 ≤ <em>i</em> ≤ <em>Q</em> - 1) must be <code>1</code> if the trip <em>i</em> is possible while satisfying the aforementioned conditions, or <code>0</code> otherwise.</p>

### 예시

<p>Let <em>N</em> = 6, <em>M</em> = 6, <em>Q</em> = 3, <em>X</em> = [5, 1, 1, 3, 3, 5], <em>Y</em> = [1, 2, 3, 4, 0, 2], <em>S</em> = [4, 4, 5], <em>E</em> = [2, 2, 4], <em>L</em> = [1, 2, 3], and <em>R</em> = [2, 2, 4].</p>

<p>The grader calls <code>check_validity(6, [5, 1, 1, 3, 3, 5], [1, 2, 3, 4, 0, 2], [4, 4, 5], [2, 2, 4], [1, 2, 3], [2, 2, 4])</code>.</p>

<p style="text-align: center;"><img alt="" src="https://upload.acmicpc.net/6a91c54d-b290-482f-ae56-488e7a0f6634/-/preview/" style="width: 210px; height: 140px;"></p>

<p>For the trip 0, you can travel from the city 4 to the city 2 as follows:</p>

<ul>
<li>Start at the city 4 (You are in human form)</li>
<li>Move to the city 3 (You are in human form)</li>
<li>Move to the city 1 (You are in human form)</li>
<li>Transform yourself into wolf form (You are in wolf form)</li>
<li>Move to the city 2 (You are in wolf form)</li>
</ul>

<p>For the trips 1 and 2, you cannot travel between the given cities.</p>

<p>Hence, your program should return [1, 0, 0].</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>7</td><td class="subtask-body"><p><em>N</em> ≤ 100, <em>M</em> ≤ 200, <em>Q</em> ≤ 100</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>8</td><td class="subtask-body"><p><em>N</em> ≤ 3,000, <em>M</em> ≤ 6,000, <em>Q</em> ≤ 3,000</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>34</td><td class="subtask-body"><p><em>M</em> = <em>N</em> - 1&nbsp;and each city is incident to at most 2 roads (the cities are connected in a line)</p>
</td></tr><tr data-subtask-id="4"><td>4</td><td>51</td><td class="subtask-body"><p>No additional constraints</p>
</td></tr></tbody></table></div>

### 샘플 그레이더

<p>The sample grader reads the input in the following format:</p>

<ul>
<li>line 1: <em>N</em> <em>M</em> <em>Q</em></li>
<li>line 2 + <em>j</em> (0 ≤ <em>j</em> ≤ <em>M</em> - 1): <em>X<sub>j</sub></em> <em>Y<sub>j</sub></em></li>
<li>line 2 + <em>M</em> + <em>i</em> (0 ≤ <em>i</em> ≤ <em>Q</em> - 1): <em>S<sub>i</sub></em> <em>E<sub>i</sub></em> <em>L<sub>i</sub></em> <em>R<sub>i</sub></em></li>
</ul>

<p>The sample grader prints the return value of <code>check_validity</code> in the following format:</p>

<ul>
<li>line&nbsp;1 + <em>i</em> (0 ≤ <em>i</em> ≤ <em>Q</em> - 1): <em>A<sub>i</sub></em></li>
</ul>

### 첨부

<ul>
<li><a href="https://upload.acmicpc.net/ba9d0304-5318-40f2-8378-d551001a1123/">werewolf.h</a></li>
<li><a href="https://upload.acmicpc.net/3e273976-186f-44c9-8be6-016c56ee6467/">werewolf.cpp</a></li>
<li><a href="https://upload.acmicpc.net/d97bcdeb-1d9a-434f-8a5b-e3b33a2f1bf6/">grader.cpp</a></li>
<li><a href="https://upload.acmicpc.net/1222b25d-9390-4189-b6e9-b37dfc82815d/">sample-01.txt</a></li>
<li><a href="https://upload.acmicpc.net/9172949f-ae39-4066-8289-459e3ab431e4/">sample-02.txt</a></li>
</ul>

