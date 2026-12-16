# [Diamond IV] Isolated Island - 30906 

[문제 링크](https://acmicpc.net/problem/30906) 

### 성능 요약

메모리: 2224 KB, 시간: 1 ms, 언어: C++17

### 분류

애드 혹, 쌍대 그래프, 그래프, 평면 그래프

### 제출 일자

2026년 12월 16일 17:29:00

### 문제 설명

<p>On a small island far far away, a handful of old men live isolated from the rest of the world. The entire island is divided into plots of land by fences, and each old man owns a single plot of land bounded by fences on all sides. (The region outside all fences is the ocean.) Each of the inhabitants needs fish to survive and the only place where they can fish is the ocean surrounding them. Since not every plot of land is connected to the ocean, some of the men might need to pass through the land of others before being able to fish. The men can cross a single fence at a time, but cannot go through fenceposts or locations where fences intersect.</p>

<p>Unfortunately, the old men are greedy. They demand one fish each time a person wants to enter their land. Since they do not want to lose too much fish to the others, every old man chooses a route that minimizes the number of fish he has to pay to get to the ocean.</p>

<p>Over the years, this has led to rivalry between the old men. Each man hates all other men who have to pay less than him to reach the ocean. Two men only <em>like</em> each other if they have to pay the same amount of fish to reach the ocean.</p>

<p style="text-align: center;"><img alt="" src="https://upload.acmicpc.net/8949c3d1-7cab-46da-8c5f-9e2597c0b065/-/preview/" style="width: 200px; height: 200px;"> <img alt="" src="https://upload.acmicpc.net/aa667d78-81db-4881-91ff-d1998a61720d/-/preview/" style="width: 371px; height: 200px;"> <img alt="" src="https://upload.acmicpc.net/d026e409-c77c-4107-bc1b-451fa8cff022/-/preview/" style="width: 200px; height: 200px;"></p>

<p style="text-align: center;">Figure I.1: Illustrations of the first three Sample Inputs. In Sample Input 1, every man has direct access to the ocean, so they all like each other. In Sample Input 2, there does not exist a pair of neighbours who like each other, because the man living in the middle needs to pay one fish, whereas all of his neighbours do not have to pay any fish to reach the ocean. In Sample Input 3, there are six men, some of whom are friendly neighbours.</p>

<p>The natural question which now occurs is: are there some old men on this island who are neighbours (owning land on opposite sides of a single fence) and like each other? See Figure I.1 for two islands with opposite answers to this question.</p>

### 입력 

 <p>The input consists of:</p>

<ul>
<li>One line with an integer $n$ ($3 \le n \le 1000$), the number of fences.</li>
<li>$n$ lines, each with four integers $x_1$, $y_1$, $x_2$, and $y_2$ ($\left|x_1\right|, \left|y_1\right|, \left|x_2\right|, \left|y_2\right|\leq 10^6$, $(x_1,y_1)\neq(x_2,y_2)$), indicating a straight fence between fenceposts at $(x_1,y_1)$ and $(x_2, y_2)$.</li>
</ul>

<p>Note that fences may intersect internally, and that three or more fences may intersect in the same location.</p>

<p>It is guaranteed that any two fences intersect only in at most one point. Furthermore, after crossing a single fence, one always ends up in a different region. All regions together form a single island, where any region can be reached from any other region.</p>

### 출력 

 <p>If there exists a pair of neighbours who like each other, then output "<code>yes</code>". Otherwise, output "<code>no</code>".</p>

