# [Ruby V] Triple Jump - 17665 

[문제 링크](https://acmicpc.net/problem/17665) 

### 성능 요약

메모리: 41768 KB, 시간: 394 ms, 언어: C++17, 점수: 100점

### 분류

자료 구조, 느리게 갱신되는 세그먼트 트리, 오프라인 쿼리, 세그먼트 트리

### 제출 일자

2026년 12월 07일 11:36:32

### 문제 설명

<p>There is a very long straight road, which consists of N sections numbered from 1 through N. Each section has specific firmness, and the firmness of the section i (1 ≤ i ≤ N) is A<sub>i</sub>.</p>

<p>JOI-kun, the gifted sport star, is going to play triple jump. A triple jump consists of three consecutive jumps. Let a, b, c be the numbers of sections at which JOI-kun takes off, then the following conditions should be met.</p>

<ul>
<li>a &lt; b &lt; c. Namely, the numbers of the sections should be increasing.</li>
<li>b − a ≤ c − b. Namely, the jumping distance of the first jump should be less than or equal to the jumping distance of the second jump.</li>
</ul>

<p>JOI-kun is going to perform Q triple jumps. In the j-th (1 ≤ j ≤ Q) triple jump, he should take off at sections whose numbers are in the range of L<sub>j</sub> to R<sub>j</sub>. In other words, L<sub>j</sub> ≤ a &lt; b &lt; c ≤ R<sub>j</sub> must be hold.</p>

<p>JOI-kun wants to take off at firmer sections. For each triple jump, JOI-kun is curious to know the maximum sum of firmness of the sections at which JOI-kun takes off.</p>

<p>Write a program that, given the number of sections and the information of triple jumps, calculates for each triple jump the maximum sum of firmness of the sections at which JOI-kun takes off.</p>

### 입력 

 <p>Read the following data from the standard input. All the values in the input are integers.</p>

<pre>N
A<sub>1</sub> A<sub>2</sub> · · · A<sub>N</sub>
Q
L<sub>1</sub> R<sub>1</sub>
L<sub>2</sub> R<sub>2</sub>
. . .
L<sub>Q</sub> R<sub>Q</sub></pre>

### 출력 

 <p>Write Q lines to the standard output. The j-th (1 ≤ j ≤ Q) line should contain the maximum sum of firmness of the sections at which JOI-kun takes off in the j-th triple jump.</p>

### 서브태스크

<div class="table-responsive"><table class="table table-bordered td-middle subtask-table" style="width: 100%;"><thead><tr><th style="width: 5%;">번호</th><th style="width: 5%;">배점</th><th style="width: 90%;">제한</th></tr></thead><tbody><tr data-subtask-id="1"><td>1</td><td>5</td><td class="subtask-body"><p>N ≤ 100, Q ≤ 100.</p>
</td></tr><tr data-subtask-id="2"><td>2</td><td>14</td><td class="subtask-body"><p>N ≤ 5 000.</p>
</td></tr><tr data-subtask-id="3"><td>3</td><td>27</td><td class="subtask-body"><p>N ≤ 200 000, Q = 1, L<sub>1</sub> = 1, R<sub>1</sub> = N.</p>
</td></tr><tr data-subtask-id="4"><td>4</td><td>54</td><td class="subtask-body"><p>No additional constraints.</p>
</td></tr></tbody></table></div>

