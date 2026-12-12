# Geometry 2D

2 次元ユークリッド平面上の点・直線・半直線・線分・円・多角形を扱うライブラリです。

本書は実装前の API 仕様書です。コードブロックは宣言または使用例であり、実装本体ではありません。点と線は参考記事 [1–3] のうち、特に [2]「現時点での完成品」、[3]「今回の全容」を互換性の基準とします。円と多角形は [4] を参考にした新規設計です。

## 目次

- [公開関数一覧](#公開関数一覧)
- [共通仕様](#共通仕様)
- [Point](#point)
- [Line / Ray / Segment](#line--ray--segment)
- [Circle](#circle)
- [Polygon](#polygon)
- [Appendix](#appendix)
- [参考資料](#参考資料)

## 公開関数一覧

### 共通

| 関数・演算子 | 概要 |
| --- | --- |
| [`sgn`](#sgn) | EPS を考慮して実数の符号を −1・0・1 で返す。 |

### 点・ベクトル（geometry2d）

| 関数・演算子 | 概要 |
| --- | --- |
| [`Point()`](#api-point-point-point-x-y)、[`Point(x, y)`](#api-point-point-point-x-y) | 原点または指定座標の点を作る。 |
| [`+p`](#api-point-unary)、[`-p`](#api-point-unary) | 元のベクトルまたは逆向きのベクトルを返す。 |
| [`p + q`](#api-point-arithmetic)、[`p - q`](#api-point-arithmetic)、[`p * k`](#api-point-arithmetic)、[`k * p`](#api-point-arithmetic)、[`p / k`](#api-point-arithmetic) | ベクトルの和・差、スカラー倍・除算を計算する。 |
| [`p += q`](#api-point-assignment)、[`p -= q`](#api-point-assignment)、[`p *= k`](#api-point-assignment)、[`p /= k`](#api-point-assignment) | 演算結果で点を更新し、更新後の値をコピーして返す。 |
| [`lengthSquare`](#lengthsquare) | ベクトルの長さの二乗を返す。 |
| [`length`](#length) | ベクトルの長さを返す。 |
| [`dot`](#dot) | 2 ベクトルの内積を返す。 |
| [`cross`](#cross) | 2 ベクトルの外積の符号付きスカラー値を返す。 |
| [`distanceFrom`](#distancefrom) | 指定した点までの距離を返す。 |
| [`normalized`](#normalized) | 同じ方向の単位ベクトルを返す。 |
| [`isZero`](#iszero) | 両成分がそれぞれ EPS 以内で 0 とみなせるか判定する。 |
| [`normalUnitVector`](#normalunitvector) | 反時計回りに 90 度回した単位法線ベクトルを返す。 |
| [`rotation`](#rotation) | 指定したラジアン角だけ原点の周りに回転する。 |
| [`angle`](#angle) | ベクトルの偏角をラジアンで返す。 |
| [`Point::operator==`](#api-point-comparison)、[`operator==`](#api-point-comparison)、[`operator!=`](#api-point-comparison)、[`operator<`](#api-point-comparison) | メンバの等値判定は厳密比較。非メンバの等値・不等値判定と辞書順比較は EPS を使う。 |
| [`operator<<`](#api-point-streams)、[`operator>>`](#api-point-streams) | 点を `(x,y)` 形式で出力し、空白区切りの 2 座標を入力する。 |
| [`iSP`](#isp) | 有向線分に対する点の位置を、左・右・始点の後方・終点の先・線分上に分類する。 |
| [`angletype`](#angletype) | 中央の点を頂点とする角を鋭角側・直角・鈍角側に分類する。 |

### 直線・半直線・線分（line2d）

| 関数・演算子 | 概要 |
| --- | --- |
| [`Line()`](#api-line-line-line-begin-end-line-a-b-c)、[`Line(begin, end)`](#api-line-line-line-begin-end-line-a-b-c)、[`Line(a, b, c)`](#api-line-line-line-begin-end-line-a-b-c) | 両端を原点に初期化するか、2 点または直線の方程式から作る。 |
| [`vec`](#api-line-vec-countervec)、[`countervec`](#api-line-vec-countervec) | それぞれ始点から終点、終点から始点へのベクトルを返す。 |
| [`lineIntersection`](#lineintersection) | 2 直線の交点を求める旧 API。平行なら `error_val`。始点の後方の交点は逆側に返る。 |
| [`segmentIntersection`](#segmentintersection) | 2 線分が交わるかと交点を返す。共線で接触する場合も座標は `error_val`。 |
| [`distanceBetweenPointAndLine`](#distancebetweenpointandline) | 点から直線までの最短距離を返す。 |
| [`distanceBetweenPointAndRay`](#distancebetweenpointandray) | 点から半直線までの最短距離を返す。 |
| [`distanceBetweenPointAndSegment`](#distancebetweenpointandsegment) | 点から線分までの最短距離を返す。 |
| [`distanceBetweenSegmentAndSegment`](#distancebetweensegmentandsegment) | 2 線分間の最短距離を返す。 |
| [`projection`](#projection) | 点から直線に下ろした垂線の足を返す。 |
| [`reflection`](#reflection) | 直線を軸として点を鏡映する。 |

### 円（circle2d）

| 関数・演算子 | 概要 |
| --- | --- |
| [`Circle()`](#api-circle-circle-circle-center-radius)、[`Circle(center, radius)`](#api-circle-circle-circle-center-radius) | 原点を中心とする半径 0 の円、または指定した中心・半径の円を作る。 |
| [`diameterCircle`](#diametercircle) | 2 点を直径の両端とする円を返す。 |
| [`pointOnCircle`](#pointoncircle) | 指定した偏角にある円周上の点を返す。 |
| [`area`](#api-circle-area) | 円板の面積を返す。 |
| [`circumference`](#circumference) | 円周の長さを返す。 |
| [`arcLength`](#arclength) | 中心角に対応する弧の長さを返す。 |
| [`sectorArea`](#sectorarea) | 中心角に対応する扇形の面積を返す。 |
| [`segmentArea`](#segmentarea) | 弧と弦で囲まれた円弓形の面積を返す。 |
| [`contains`](#api-circle-contains) | 点を円の外部（0）・円周上（1）・内部（2）に分類する。 |
| [`circleRelation`](#circlerelation) | 正半径の 2 円を、一致・内包・内接・交差・外接・分離に分類する。 |
| [`circleLineIntersection`](#circlelineintersection) | 円周と直線の交点を直線の向きに沿って順に返す。 |
| [`circleRayIntersection`](#circlerayintersection) | 円周と半直線の交点を始点に近い順に返す。 |
| [`circleSegmentIntersection`](#circlesegmentintersection) | 円周と線分の交点を始点に近い順に返す。 |
| [`circleCircleIntersection`](#circlecircleintersection) | 2 円周の交点数と座標を返す。正半径の円が一致するときは個数が −1。 |
| [`intersectsCircleLine`](#api-circle-intersectscircleline-intersectscircleray-intersectscirclesegment)、[`intersectsCircleRay`](#api-circle-intersectscircleline-intersectscircleray-intersectscirclesegment)、[`intersectsCircleSegment`](#api-circle-intersectscircleline-intersectscircleray-intersectscirclesegment) | 円周がそれぞれ直線・半直線・線分と共通点を持つか判定する。 |
| [`intersectsCircleCircle`](#intersectscirclecircle) | 2 円周が共通点を持つか判定する。 |
| [`overlapsDiskLine`](#api-circle-overlapsdiskline-overlapsdiskray-overlapsdisksegment-overlapsdiskdisk)、[`overlapsDiskRay`](#api-circle-overlapsdiskline-overlapsdiskray-overlapsdisksegment-overlapsdiskdisk)、[`overlapsDiskSegment`](#api-circle-overlapsdiskline-overlapsdiskray-overlapsdisksegment-overlapsdiskdisk)、[`overlapsDiskDisk`](#api-circle-overlapsdiskline-overlapsdiskray-overlapsdisksegment-overlapsdiskdisk) | 閉円板がそれぞれ直線・半直線・線分・閉円板と重なるか判定する。 |
| [`distanceBetweenPointAndCircle`](#api-circle-distancebetweenpointandcircle-distancebetweenpointanddisk)、[`distanceBetweenPointAndDisk`](#api-circle-distancebetweenpointandcircle-distancebetweenpointanddisk) | 点からそれぞれ円周・閉円板までの最短距離を返す。 |
| [`distanceBetweenCircleAndLine`](#api-circle-distancebetweencircleandline-distancebetweencircleandray-distancebetweencircleandsegment)、[`distanceBetweenCircleAndRay`](#api-circle-distancebetweencircleandline-distancebetweencircleandray-distancebetweencircleandsegment)、[`distanceBetweenCircleAndSegment`](#api-circle-distancebetweencircleandline-distancebetweencircleandray-distancebetweencircleandsegment) | 円周からそれぞれ直線・半直線・線分までの最短距離を返す。 |
| [`distanceBetweenDiskAndLine`](#api-circle-distancebetweendiskandline-distancebetweendiskandray-distancebetweendiskandsegment)、[`distanceBetweenDiskAndRay`](#api-circle-distancebetweendiskandline-distancebetweendiskandray-distancebetweendiskandsegment)、[`distanceBetweenDiskAndSegment`](#api-circle-distancebetweendiskandline-distancebetweendiskandray-distancebetweendiskandsegment) | 閉円板からそれぞれ直線・半直線・線分までの最短距離を返す。 |
| [`distanceBetweenCircleAndCircle`](#api-circle-distancebetweencircleandcircle-distancebetweendiskanddisk)、[`distanceBetweenDiskAndDisk`](#api-circle-distancebetweencircleandcircle-distancebetweendiskanddisk) | それぞれ円周同士・閉円板同士の最短距離を返す。 |
| [`tangentPoints`](#tangentpoints) | 指定した点から円に引ける接線の接点を返す。 |
| [`tangentLines`](#tangentlines) | 指定した点を通る円の接線を返す。 |
| [`commonTangents`](#commontangents) | 2 円の共通接線の本数と直線を返す。 |
| [`intersectionArea`](#intersectionarea) | 2 円板の共通部分の面積を返す。 |
| [`unionArea`](#unionarea) | 2 円板の和集合の面積を返す。 |
| [`circumcircle`](#circumcircle) | 三角形の外接円を返す。退化時は空の optional。 |
| [`incircle`](#incircle) | 三角形の内接円を返す。退化時は空の optional。 |
| [`minimumEnclosingCircle`](#minimumenclosingcircle) | 全入力点を覆う最小の閉円板を返す。入力が空なら空の optional。 |

### 多角形・点集合・三角形（polygon2d）

| 関数・演算子 | 概要 |
| --- | --- |
| [`Polygon()`](#api-polygon-polygon-polygon-n-polygon)、[`Polygon(n)`](#api-polygon-polygon-polygon-n-polygon)、[`Polygon{…}`](#api-polygon-polygon-polygon-n-polygon) | 空の頂点列、原点 n 個の列、または指定した頂点列を作る。 |
| [`edges`](#edges) | 多角形の辺を頂点順に線分として返す。 |
| [`signedArea`](#signedarea) | 符号付き面積を返す。反時計回りを正とする。 |
| [`area`](#api-polygon-area) | 多角形の面積を返す。 |
| [`perimeter`](#perimeter) | 多角形の周長を返す。 |
| [`orientation`](#orientation) | 符号付き面積の符号から頂点列の向きを返す。 |
| [`centroid`](#centroid) | 一様密度の多角形領域の重心を返す。 |
| [`isSimple`](#issimple) | 頂点列が自己交差や辺の重複のない単純多角形を作るか判定する。 |
| [`isConvex`](#isconvex) | 単純多角形が凸か判定する。狭義凸も指定できる。 |
| [`convexHull`](#convexhull) | 点集合の凸包を返す。辺上の共線点を残すか指定できる。 |
| [`contains`](#api-polygon-contains) | 点を多角形の外部（0）・境界（1）・内部（2）に分類する。 |
| [`containsConvex`](#containsconvex) | 反時計回りの狭義凸多角形で、点の内外を二分探索で判定する。 |
| [`convexCut`](#convexcut) | 凸集合を有向直線で切り、左側の閉半平面との共通部分を返す。 |
| [`convexIntersection`](#convexintersection) | 2 凸多角形の共通部分を返す。点・線分だけの接触も含む。 |
| [`convexIntersectionArea`](#convexintersectionarea) | 2 凸多角形の共通部分の面積を返す。 |
| [`convexUnionArea`](#convexunionarea) | 2 凸多角形の和集合の面積を返す。 |
| [`convexDiameterPair`](#convexdiameterpair) | 凸多角形の最遠頂点対の添字を返す。 |
| [`convexDiameter`](#convexdiameter) | 凸多角形の直径を返す。 |
| [`farthestPair`](#farthestpair) | 入力点集合の最遠点対を元の添字で返す。 |
| [`closestPair`](#closestpair) | 入力点集合の最近点対を元の添字で返す。 |
| [`convexTangentIndices`](#convextangentindices) | 外部の点から凸多角形に引いた接線の接点を頂点の添字で返す。 |
| [`intersectsPolygonSegment`](#intersectspolygonsegment) | 線分が多角形の境界に触れるか判定する。 |
| [`overlapsPolygonSegment`](#overlapspolygonsegment) | 線分が多角形の境界または内部と重なるか判定する。 |
| [`intersectsPolygonPolygon`](#intersectspolygonpolygon) | 2 多角形の境界同士が交わるか判定する。 |
| [`overlapsPolygonPolygon`](#overlapspolygonpolygon) | 包含も含め、2 つの閉多角形領域が重なるか判定する。 |
| [`distanceBetweenPointAndPolygonBoundary`](#api-polygon-distancebetweenpointandpolygonboundary-distancebetweenpointandpolygon)、[`distanceBetweenPointAndPolygon`](#api-polygon-distancebetweenpointandpolygonboundary-distancebetweenpointandpolygon) | 点からそれぞれ多角形の境界・閉領域までの最短距離を返す。 |
| [`distanceBetweenPolygonBoundaries`](#api-polygon-distancebetweenpolygonboundaries-distancebetweenpolygonandpolygon)、[`distanceBetweenPolygonAndPolygon`](#api-polygon-distancebetweenpolygonboundaries-distancebetweenpolygonandpolygon) | それぞれ多角形の境界同士・閉領域同士の最短距離を返す。 |
| [`polygonCircleIntersectionArea`](#polygoncircleintersectionarea) | 多角形と円板の共通部分の面積を返す。 |
| [`polygonCircleUnionArea`](#polygoncircleunionarea) | 多角形と円板の和集合の面積を返す。 |
| [`triangleArea`](#trianglearea) | 3 点が作る三角形の面積を返す。 |
| [`triangleCentroid`](#trianglecentroid) | 3 頂点の平均を重心として返す。 |
| [`triangleIncenter`](#api-polygon-triangleincenter-trianglecircumcenter-triangleorthocenter)、[`triangleCircumcenter`](#api-polygon-triangleincenter-trianglecircumcenter-triangleorthocenter)、[`triangleOrthocenter`](#api-polygon-triangleincenter-trianglecircumcenter-triangleorthocenter) | それぞれ三角形の内心・外心・垂心を返す。退化時は空の optional。 |

## 共通仕様

### 名前空間

| 名前空間 | 内容 |
| --- | --- |
| `geometry2d` | `Point`, `EPS`, `sgn`, `iSP`, `angletype`, `error_val` |
| `geometry2d::line2d` | `Line`, `Ray`, `Segment` および線の演算 |
| `geometry2d::circle2d` | `Circle` および円の演算（新規） |
| `geometry2d::polygon2d` | `Polygon` および多角形の演算（新規） |

### ヘッダ（新規の配置案）

```text
geometry2d.hpp
geometry2d/
    point.hpp
    line.hpp
    circle.hpp
    polygon.hpp
```

`geometry2d.hpp` は全機能をまとめて公開します。依存方向は `point` → `line` → `circle` → `polygon`（右側が左側に依存可能）とします。C++17 以上を対象とし、新規 API の引数は原則 `const&`、返り値は値渡しとします。各節の宣言は対応する名前空間内のものです。標準ライブラリの型は `std::` を明示します。

### 共通制約・数値精度

- 座標・距離・角度・面積・半径は `double`。角度はラジアン、反時計回りを正とします。
- 全入力は有限値であり、途中の演算でオーバーフロー・アンダーフローによる判定破綻が起きないことを仮定します。
- 厳密な整数幾何ではありません。座標スケールや近接・ほぼ平行な配置により結果が不安定になる場合があります。絶対誤差 `EPS` が最終出力の誤差保証を意味するわけではありません。
- 新規 API は距離の差や外積等の符号判定に `sgn` を用います。距離・外積・内積は単位が異なるため、判定に必要な精度が得られる入力に限ります。特に円の交点数・接線数等では EPS による同一視が幾何学的分類と矛盾する極端に近い配置を対象外とします。
- `sqrt` の理論上非負の引数は `max(0.0, x)`、`acos` の引数は `[-1, 1]` に丸められるようにします。存在判定を省略して平方根の丸めだけで処理してはいけません。
- 点・線の原コードには例外や `assert` による制約チェックが十分に存在しません。制約を満たさない呼び出しの結果は保証しません。
- 時間計算量は実数基本演算・三角関数を定数時間と仮定したものです。新規 API の戻り値の配列生成も含めます。

### 定数・エラー値

```cpp
const double EPS = 1e-10;
const Point error_val = {114514.0, -191981.0};
```

`error_val` は旧 API の特別な点です。実在する座標と区別できないため、旧 API で解なしを判定する場合、その点が正解にならないことを呼び出し側で保証してください。新規 API では原則として空の配列・`std::optional`・個数などで解なしを表します。

### sgn

```cpp
int sgn(const double a);
```

$a<-\mathrm{EPS}$ なら `-1`、$a>\mathrm{EPS}$ なら `1`、それ以外なら `0` を返します。境界の $\pm\mathrm{EPS}$ も `0` です。

**制約**

- `a` は有限値。

**計算量**

- $O(1)$

### 新規 API の共通規約

- `contains` 系は `0`（外部）、`1`（境界）、`2`（内部）を返します。
- `Intersection` は境界の交点を返す関数、`intersects` は共通点の有無、`overlaps` は閉領域同士の共通部分の有無を返す関数です（接触も含む）。個別の記述を優先します。
- `distanceBetween...` は個別に指定した集合間の最小距離を返します。円・多角形については境界と閉領域の距離を別名で区別します。
- 新規 API のソートには `Point::operator<` 相当の EPS 比較を使用せず、座標の厳密な辞書順（`x`、次いで `y`）を使用します。近似等値は必要な幾何判定にのみ用います。
- `Ray` と `Segment` は `Line` の別名なので、円との演算等では `circleLineIntersection` / `circleRayIntersection` / `circleSegmentIntersection` のように名前を分けます。

## Point

`geometry2d::Point` は点とベクトルを兼ねる構造体です。以下は [2] の完成コードの API を記録したものです。新規メンバは追加しません。

### データメンバ

```cpp
double x, y;
```

それぞれ x 座標、y 座標です。直接読み書きできます。

<a id="api-point-point-point-x-y"></a>

### コンストラクタ

```cpp
(1) Point p;
(2) Point p(double x, double y);
```

(1) 原点、(2) 指定した座標を作ります。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-point-unary"></a>

### 単項演算子

```cpp
Point operator+() const;
Point operator-() const;
```

`+p` はコピー、`-p` は両成分の符号を反転した点です。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-point-arithmetic"></a>

### 加減算・定数倍

```cpp
Point operator+(const Point& b) const;
Point operator-(const Point& b) const;
Point operator*(const double b) const;
Point operator/(const double b) const;
Point operator*(double a, const Point& b);
```

成分ごとの加減算・スカラー乗除を行います。最後は非メンバ関数で左からのスカラー倍です。点同士の積は定義されません。

**制約**

- 除算では `b != 0.0`。

**計算量**

- $O(1)$

<a id="api-point-assignment"></a>

### 複合代入演算子

```cpp
Point operator+=(const Point& b);
Point operator-=(const Point& b);
Point operator*=(const double b);
Point operator/=(const double b);
```

自分自身を更新し、更新後の値をコピーして返します。原コード通り戻り値は `Point&` ではありません。

**制約**

- 除算では `b != 0.0`。

**計算量**

- $O(1)$

### lengthSquare

```cpp
double p.lengthSquare() const;
```

$x^2+y^2$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### length

```cpp
double p.length() const;
```

$\sqrt{x^2+y^2}$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### dot

```cpp
double p.dot(const Point& b) const;
```

$p.x\,b.x+p.y\,b.y$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### cross

```cpp
double p.cross(const Point& b) const;
```

$p.x\,b.y-p.y\,b.x$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### distanceFrom

```cpp
double p.distanceFrom(const Point& b) const;
```

2 点間のユークリッド距離を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### normalized

```cpp
Point p.normalized() const;
```

同方向の長さ 1 のベクトルを返します。

**制約**

- `p.length() > 0`。

**計算量**

- $O(1)$

### isZero

```cpp
bool p.isZero() const;
```

両成分について `sgn` が 0 であるとき `true`。長さを判定する関数ではありません。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### normalUnitVector

```cpp
Point p.normalUnitVector() const;
```

`p` を反時計回りに 90 度回転させて正規化したベクトルを返します。

**制約**

- `p.length() > 0`。

**計算量**

- $O(1)$

### rotation

```cpp
Point p.rotation(double arg) const;
```

原点を中心に `arg` ラジアン反時計回りに回転させます。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### angle

```cpp
double p.angle() const;
```

`atan2(p.y, p.x)` の値（通常 $[-\pi,\pi]$）を返します。原点の幾何学的な偏角は定義されません。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-point-comparison"></a>

### 比較演算子

```cpp
bool Point::operator==(const Point& b);
bool operator==(const Point& a, const Point& b);
bool operator!=(const Point& a, const Point& b);
bool operator<(const Point& a, const Point& b);
```

メンバの `==` は座標の厳密比較、非メンバの `==` は各座標差の `sgn` による近似比較です。非メンバの `!=` は非メンバ等値判定の否定です。`<` は x 座標差の `sgn` を優先し、0 なら y 座標差の `sgn` で比較します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

**注意**：原コードでは `==` が二重に定義されており、左辺の const 性や言語規格により選択される比較が異なることがあります。EPS 付き `<` は一般には狭義弱順序を満たさないため、任意の入力の `std::sort` に使えるとは限りません。Appendix を参照してください。

<a id="api-point-streams"></a>

### ストリーム入出力

```cpp
template <class Char>
std::basic_ostream<Char>& operator<<(std::basic_ostream<Char>& os, const Point& v);
template <class Char>
std::basic_istream<Char>& operator>>(std::basic_istream<Char>& is, Point& v);
```

出力形式は `(x,y)`。入力は空白区切りの `x y` です。数値の精度はストリーム設定に従います。返り値は元のストリームです。

**制約**

- 入力時に必要な 2 個の数値が読み取れる。

**計算量**

- 固定精度の数値入出力を単位とすると $O(1)$。

### iSP

```cpp
int iSP(const Point& a, const Point& b, const Point& c);
```

有向ベクトル $b-a$ から見た $c$ の位置を分類します。

| 返り値 | 意味 |
| --- | --- |
| `1` | 左側 |
| `-1` | 右側 |
| `2` | 同一直線上で b より先 |
| `-2` | 同一直線上で a より後ろ |
| `0` | 線分 ab 上（端点を含む） |

原コードの判定順序は外積の符号、$(b-a)\cdot(c-b)$ の正判定、$(a-b)\cdot(c-a)$ の正判定、残りの順です。

**制約**

- `a` と `b` は異なる点。

**計算量**

- $O(1)$

### angletype

```cpp
int angletype(const Point& a, const Point& b, const Point& c);
```

$(a-b)\cdot(c-b)$ の `sgn` が正、0、負のとき、それぞれ `0`（鋭角側）、`1`（直角）、`2`（鈍角側）を返します。0 度・180 度もそれぞれ `0`・`2` です。

**制約**

- 意味のある角として扱う場合 `a != b` かつ `c != b`（厳密な座標比較）。

**計算量**

- $O(1)$

## Line / Ray / Segment

`geometry2d::line2d` に属します。以下は [3] の完成コードに対応します。

### データメンバ・型エイリアス

```cpp
// Line の公開データメンバ
Point begin, end;

// line2d 内の別名
typedef Line Ray;
typedef Line Segment;
```

$d=end-begin$ とすると、それぞれ次の点集合を表します。

| 型 | 点集合 | パラメータ |
| --- | --- | --- |
| `Line` | $begin+td$ | $t\in\mathbb{R}$ |
| `Ray` | $begin+td$ | $t\geq 0$ |
| `Segment` | $begin+td$ | $0\leq t\leq 1$ |

同じ型のため、どの集合として解釈するかは関数名で決まります。既存の線演算は原則 `begin` と `end` が異なることを前提とします。

<a id="api-line-line-line-begin-end-line-a-b-c"></a>

### Line のコンストラクタ

```cpp
(1) Line l;
(2) Line l(const Point& b, const Point& e);
(3) Line l(const double a, const double b, const double c);
```

(1) 両端を原点にします（有効な直線にはなりません）。(2) 両端を指定します。(3) $ax+by+c=0$ を表す 2 点を作ります。`sgn(b)==0` なら $(-c/a,0),(-c/a,1)$、そうでなければ $(0,-c/b),(1,-(a+c)/b)$ です。

**制約**

- (3) `sgn(a)` と `sgn(b)` が同時に 0 ではない。幾何演算に使用する前に方向ベクトルが非零であること。

**計算量**

- $O(1)$

原コードの `assert(-1)` は常に真であり、不正な係数を検出しません。

<a id="api-line-vec-countervec"></a>

### vec / countervec

```cpp
Point l.vec() const;
Point l.countervec() const;
```

順に `end - begin`、`begin - end` を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### lineIntersection

```cpp
Point lineIntersection(const Line& l1, const Line& l2);
```

2 直線が EPS 判定で平行なら `error_val` を返します（一致も含む）。そうでなければ、原コードの返り値は次式です。ここで $u=l_1.end-l_1.begin$、$v=l_2.end-l_2.begin$ とします。

$$
l_1.begin+u\left|\frac{(l_2.end-l_1.begin)\times v}{u\times v}\right|
$$

本来の用途は直線の交点取得ですが、絶対値のため交点が `l1.begin` の後方にある場合に誤った位置を返します。

**制約**

- 両直線の方向ベクトルが非零。

**計算量**

- $O(1)$

**互換性注意**：今回は記事通りの挙動を記録し、修正を行いません。新規 API ではこの式を交点計算の根拠にしません。

### segmentIntersection

```cpp
std::pair<bool, Point> segmentIntersection(const Segment& s1, const Segment& s2);
```

双方の端点について `iSP` の積が 0 以下であるか調べます。

- 共通部分なし：`{false, error_val}`。
- 共通部分あり、方向ベクトルの外積が厳密に 0：`{true, error_val}`。
- 共通部分あり、外積が厳密に非零：`{true, lineIntersection(s1, s2)}`。

同一直線上で端点 1 個のみを共有する場合も、原コードは `error_val` を返します。外積の厳密比較と `lineIntersection` の EPS 比較が異なるため、ほぼ平行な場合も第 2 要素が `error_val` になる可能性があります。

**制約**

- 両線分の端点が異なる。

**計算量**

- $O(1)$

### distanceBetweenPointAndLine

```cpp
double distanceBetweenPointAndLine(const Point& p, const Line& l);
```

点から直線への垂直距離を返します。

**制約**

- `l.vec().length() > 0`。

**計算量**

- $O(1)$

### distanceBetweenPointAndRay

```cpp
double distanceBetweenPointAndRay(const Point& p, const Ray& r);
```

射影が始点より後方（`sgn((p-r.begin).dot(r.vec())) < 0`）なら始点との距離、それ以外は支持直線との距離を返します。

**制約**

- `r.vec().length() > 0`。

**計算量**

- $O(1)$

### distanceBetweenPointAndSegment

```cpp
double distanceBetweenPointAndSegment(const Point& p, const Segment& s);
```

射影がいずれかの端点の外側にあると内積の `sgn` で判定した場合は近い端点との距離、それ以外は支持直線との距離を返します。

**制約**

- `s.vec().length() > 0`。

**計算量**

- $O(1)$

### distanceBetweenSegmentAndSegment

```cpp
double distanceBetweenSegmentAndSegment(const Segment& s1, const Segment& s2);
```

`segmentIntersection(s1,s2).first` が真なら 0、そうでなければ各端点と相手の線分との距離 4 個の最小値を返します。

**制約**

- 両線分の端点が異なる。

**計算量**

- $O(1)$

### projection

```cpp
Point projection(const Point& a, const Line& l);
```

点 `a` を直線 `l` に正射影した点（垂線の足）を返します。

**制約**

- `l.vec().length() > 0`。

**計算量**

- $O(1)$

### reflection

```cpp
Point reflection(const Point& a, const Line& l);
```

直線 `l` を軸として `a` を鏡映した点を返します。

**制約**

- `l.vec().length() > 0`。

**計算量**

- $O(1)$

## Circle

`geometry2d::circle2d` に属する新規 API です。`geometry2d::Point` と `geometry2d::line2d::{Line, Ray, Segment}` を使用します。

中心 $o$ と半径 $r$ の円周を $C=\{p: |p-o|=r\}$、閉円板を $D=\{p: |p-o|\leq r\}$ とします。半径 0 の場合はどちらも中心 1 点です。半径が正の円を要求する関数は個別に明記します。

### データメンバ

```cpp
Point center;
double radius;
```

公開メンバです。変更後も半径は非負である必要があります。

<a id="api-circle-circle-circle-center-radius"></a>

### Circle のコンストラクタ

```cpp
(1) Circle c;
(2) Circle c(const Point& center, double radius);
```

(1) 中心が原点、半径 0 の円。(2) 指定した中心と半径の円。

**制約**

- `radius >= 0`。

**計算量**

- $O(1)$

### diameterCircle

```cpp
Circle diameterCircle(const Point& a, const Point& b);
```

`a`, `b` を直径の両端とする円を作ります。同一点なら半径 0 になります。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### pointOnCircle

```cpp
Point pointOnCircle(const Circle& c, double theta);
```

円周上の点 $c.center+c.radius(\cos\theta,\sin\theta)$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-circle-area"></a>

### area

```cpp
double area(const Circle& c);
```

円板の面積 $\pi r^2$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### circumference

```cpp
double circumference(const Circle& c);
```

円周長 $2\pi r$ を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### arcLength

```cpp
double arcLength(const Circle& c, double theta);
```

中心角 $\theta$ の弧の長さ $r\theta$ を返します。

**制約**

- $0\leq\theta\leq 2\pi$。

**計算量**

- $O(1)$

### sectorArea

```cpp
double sectorArea(const Circle& c, double theta);
```

扇形の面積 $r^2\theta/2$ を返します。

**制約**

- $0\leq\theta\leq 2\pi$。

**計算量**

- $O(1)$

### segmentArea

```cpp
double segmentArea(const Circle& c, double theta);
```

中心角 $\theta$ の弧と弦で囲まれる円弓形の面積 $r^2(\theta-\sin\theta)/2$ を返します。

**制約**

- $0\leq\theta\leq 2\pi$。

**計算量**

- $O(1)$

<a id="api-circle-contains"></a>

### contains

```cpp
int contains(const Circle& c, const Point& p);
```

`sgn(p.distanceFrom(c.center) - c.radius)` が正、0、負ならそれぞれ `0`, `1`, `2`。半径 0 に内部はありません。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### circleRelation

```cpp
int circleRelation(const Circle& c1, const Circle& c2);
```

半径が正の 2 円周の位置関係を分類します。$d$ を中心間距離、$s=r_1+r_2$、$h=|r_1-r_2|$ とします。判定には距離差の `sgn` を使用します。

| 返り値 | 位置関係 | 条件（理論値） | 交点数 | 共通接線数 |
| --- | --- | --- | --- | --- |
| `-1` | 一致 | $d=0, h=0$ | 無限 | 無限 |
| `0` | 内包・同心で半径が異なる | $d<h$ | 0 | 0 |
| `1` | 内接 | $d=h>0$ | 1 | 1 |
| `2` | 2 点で交差 | $h<d<s$ | 2 | 2 |
| `3` | 外接 | $d=s$ | 1 | 3 |
| `4` | 外部に分離 | $s<d$ | 0 | 4 |

一致判定を最初に行います。

**制約**

- 両円の半径が正。

**計算量**

- $O(1)$

### circleLineIntersection

```cpp
std::vector<Point> circleLineIntersection(const Circle& c, const line2d::Line& l);
```

円周と直線の交点を全て返します。交点がない場合は空、接する場合は 1 点、2 点で交わる場合は 2 点を返します。`l.begin + t*l.vec()` の $t$ の昇順です。半径 0 の場合、中心が直線上なら中心のみを返します。

**設計メモ**：中心の垂線の足 $q$ と中心から直線までの距離 $d$ を用い、2 交点は $q\pm\sqrt{r^2-d^2}\,u$（$u$ は直線の単位方向ベクトル）で得られます。

**制約**

- `l.vec().length() > 0`。

**計算量**

- $O(1)$

### circleRayIntersection

```cpp
std::vector<Point> circleRayIntersection(const Circle& c, const line2d::Ray& ray);
```

支持直線との交点のうち、$t\geq0$ を満たすものを $t$ の昇順で返します。始点上の交点も含みます。

**制約**

- `ray.vec().length() > 0`。

**計算量**

- $O(1)$

### circleSegmentIntersection

```cpp
std::vector<Point> circleSegmentIntersection(const Circle& c, const line2d::Segment& s);
```

円周と線分の交点を $t$ の昇順で返します。$0\leq t\leq1$ の交点のみを含め、端点の交点も含みます。線分が円板の内部に完全に含まれ、円周に触れなければ空です。

長さ 0 の線分は点として扱い、その点が円周上なら 1 点を返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### circleCircleIntersection

```cpp
std::pair<int, std::vector<Point>> circleCircleIntersection(const Circle& c1, const Circle& c2);
```

第 1 要素は交点数、第 2 要素は交点の座標です。交点数が 0 なら空、1 なら 1 点、2 なら 2 点を格納します。正半径の円が一致する場合は `{-1, {}}` とします。半径 0 の円は点とみなし、他方の円周上にあるかを判定します。両方半径 0 で同じ点の場合も 1 点です。

交点が 2 個ある場合は中心 `c1.center` から `c2.center` を向く方向の左側、右側の順に格納します。

**設計メモ**：$d=|o_2-o_1|$、$u=(o_2-o_1)/d$、$x=(d^2+r_1^2-r_2^2)/(2d)$ とすると、交点は $o_1+xu\pm\sqrt{r_1^2-x^2}\,u_\perp$。$d=0$ は除算前に別処理します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-circle-intersectscircleline-intersectscircleray-intersectscirclesegment"></a>

### intersectsCircleLine / Ray / Segment

```cpp
bool intersectsCircleLine(const Circle& c, const line2d::Line& l);
bool intersectsCircleRay(const Circle& c, const line2d::Ray& ray);
bool intersectsCircleSegment(const Circle& c, const line2d::Segment& s);
```

対応する円周の交点配列が空でないとき `true`。接点や端点も含みます。線分全体が円板の内部にあるだけでは `false` です。

**制約**

- 直線・半直線の方向は非零。長さ 0 の線分は許容。

**計算量**

- $O(1)$

### intersectsCircleCircle

```cpp
bool intersectsCircleCircle(const Circle& c1, const Circle& c2);
```

円周同士が共通点を持つ場合に `true`。一致（交点数 -1）も含みます。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-circle-overlapsdiskline-overlapsdiskray-overlapsdisksegment-overlapsdiskdisk"></a>

### overlapsDiskLine / Ray / Segment / Disk

```cpp
bool overlapsDiskLine(const Circle& c, const line2d::Line& l);
bool overlapsDiskRay(const Circle& c, const line2d::Ray& ray);
bool overlapsDiskSegment(const Circle& c, const line2d::Segment& s);
bool overlapsDiskDisk(const Circle& c1, const Circle& c2);
```

閉円板と指定された集合が 1 点以上を共有すれば `true`。線分全体が内部にある場合や円板の内包も含みます。円板同士は中心距離が半径和以下であるかを判定します。

**制約**

- 直線・半直線の方向は非零。長さ 0 の線分は許容。

**計算量**

- $O(1)$

<a id="api-circle-distancebetweenpointandcircle-distancebetweenpointanddisk"></a>

### distanceBetweenPointAndCircle / Disk

```cpp
double distanceBetweenPointAndCircle(const Point& p, const Circle& c);
double distanceBetweenPointAndDisk(const Point& p, const Circle& c);
```

円周までの距離 $|d-r|$、閉円板までの距離 $\max(0,d-r)$ をそれぞれ返します。$d$ は中心と `p` の距離です。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-circle-distancebetweencircleandline-distancebetweencircleandray-distancebetweencircleandsegment"></a>

### distanceBetweenCircleAndLine / Ray / Segment

```cpp
double distanceBetweenCircleAndLine(const Circle& c, const line2d::Line& l);
double distanceBetweenCircleAndRay(const Circle& c, const line2d::Ray& ray);
double distanceBetweenCircleAndSegment(const Circle& c, const line2d::Segment& s);
```

円周と対応する集合との最小距離です。中心から集合への最小距離を $d_{\min}$、最大距離を $d_{\max}$ とすると、結果は $\max(0,d_{\min}-r,r-d_{\max})$ です。直線・半直線の $d_{\max}$ は無限大、線分では両端の中心距離の最大値です。

**制約**

- 直線・半直線の方向は非零。長さ 0 の線分は許容。

**計算量**

- $O(1)$

<a id="api-circle-distancebetweendiskandline-distancebetweendiskandray-distancebetweendiskandsegment"></a>

### distanceBetweenDiskAndLine / Ray / Segment

```cpp
double distanceBetweenDiskAndLine(const Circle& c, const line2d::Line& l);
double distanceBetweenDiskAndRay(const Circle& c, const line2d::Ray& ray);
double distanceBetweenDiskAndSegment(const Circle& c, const line2d::Segment& s);
```

閉円板と対応する集合との最小距離 $\max(0,d_{\min}-r)$ を返します。

**制約**

- 直線・半直線の方向は非零。長さ 0 の線分は許容。

**計算量**

- $O(1)$

<a id="api-circle-distancebetweencircleandcircle-distancebetweendiskanddisk"></a>

### distanceBetweenCircleAndCircle / DiskAndDisk

```cpp
double distanceBetweenCircleAndCircle(const Circle& c1, const Circle& c2);
double distanceBetweenDiskAndDisk(const Circle& c1, const Circle& c2);
```

円周同士の距離は $\max(0,d-r_1-r_2,|r_1-r_2|-d)$、閉円板同士の距離は $\max(0,d-r_1-r_2)$ です。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### tangentPoints

```cpp
std::vector<Point> tangentPoints(const Circle& c, const Point& p);
```

点 `p` を通る円の接線の接点を返します。内部なら 0 個、円周上なら 1 個、外部なら 2 個。2 個の場合、中心から `p` へ向いた方向の左側、右側の順です。

**制約**

- `c.radius > 0`。

**計算量**

- $O(1)$

### tangentLines

```cpp
std::vector<line2d::Line> tangentLines(const Circle& c, const Point& p);
```

点 `p` を通る円の接線を `tangentPoints` と同じ順で返します。各直線の `begin` は接点、`end` は接点に半径方向を反時計回りに 90 度回した単位ベクトルを加えた点です。`p` が接点と一致しても方向は非零です。

**制約**

- `c.radius > 0`。

**計算量**

- $O(1)$

### commonTangents

```cpp
std::pair<int, std::vector<line2d::Line>> commonTangents(const Circle& c1, const Circle& c2);
```

第 1 要素は相異なる共通接線の本数、第 2 要素はその直線群です。一致する円なら `{-1, {}}`。それ以外は `circleRelation` の表に従います。順序は未規定。各直線は第 1 円の接点を `begin` とし、半径方向を反時計回りに 90 度回した単位ベクトルを方向とします。2 円の接点が一致する場合も有効な直線を返します。

**制約**

- 両円の半径が正。

**計算量**

- $O(1)$

### intersectionArea

```cpp
double intersectionArea(const Circle& c1, const Circle& c2);
```

2 つの閉円板の共通部分の面積です。$d\geq r_1+r_2$ なら 0、$d\leq |r_1-r_2|$ なら $\pi\min(r_1,r_2)^2$。その他の場合は 2 つの円弓形の面積を足します。同心円・一致円・半径 0 も許容します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### unionArea

```cpp
double unionArea(const Circle& c1, const Circle& c2);
```

2 円板の和集合の面積を `area(c1)+area(c2)-intersectionArea(c1,c2)` により返します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### circumcircle

```cpp
std::optional<Circle> circumcircle(const Point& a, const Point& b, const Point& c);
```

3 点を通る外接円を返します。重複点または同一直線上の 3 点なら `std::nullopt`。外心を垂直二等分線の交点として求められますが、既存の `lineIntersection` の絶対値付き式は使いません。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### incircle

```cpp
std::optional<Circle> incircle(const Point& a, const Point& b, const Point& c);
```

三角形の内接円を返します。中心は辺長による頂点の加重平均、半径は面積の 2 倍を周長で割った値です。三角形が退化している場合は `std::nullopt`。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### minimumEnclosingCircle

```cpp
std::optional<Circle> minimumEnclosingCircle(const std::vector<Point>& points);
```

全点を含む最小半径の閉円板を返します。空集合なら `std::nullopt`、1 点または全点が同一点なら半径 0。重複点・共線点も許容します。乱択増分法を想定し、入力を変更しません。

**制約**

- 共通制約を満たす。

**計算量**

- $n=points.size()$ として期待 $O(n)$、最悪 $O(n^3)$。補助領域 $O(n)$。

## Polygon

`geometry2d::polygon2d` に属する新規 API です。頂点列をそのまま扱えるよう、専用クラスではなく型エイリアスとします。

### 型定義

```cpp
using Polygon = std::vector<Point>;
```

頂点 $p_0,\ldots,p_{n-1}$ を周回順に格納します。最後の頂点から最初の頂点への辺は暗黙に存在し、末尾に先頭頂点を重ねません。

一般の面積・領域演算は、特記のない限り単純多角形（$n\geq3$、自己交差なし、相異なる頂点、面積が正）を対象とします。時計回り・反時計回りのどちらも許容します。穴は扱いません。凸多角形用の高速 API では、反時計回りかつ全ての連続 3 頂点で左折する狭義凸多角形を要求する場合があります。

凸包・凸切断・凸多角形の共通部分の返り値は、空、1 点、2 点（線分）となることがあります。これは通常の多角形ではなく退化凸集合です。各関数の制約を確認してください。

以降 $n=P.size()$、2 多角形を扱う場合は $m=Q.size()$ とします。

<a id="api-polygon-polygon-polygon-n-polygon"></a>

### コンストラクタ（std::vector）

```cpp
(1) Polygon P;
(2) Polygon P(n);
(3) Polygon P = {p0, p1, /* ... */};
```

通常の `std::vector<Point>` と同様に構築します。(1) 空、(2) 原点 n 個、(3) 指定頂点列。構築時は単純多角形かどうかを検証しません。

**制約**

- `n >= 0`。

**計算量**

- (1) $O(1)$、(2)(3) $O(n)$。

### edges

```cpp
std::vector<line2d::Segment> edges(const Polygon& P);
```

辺を頂点順に返します。空または 1 点なら空、2 点なら 1 本の線分、3 点以上なら閉じた n 本の線分を返します。

**制約**

- 頂点列に連続した同一点がない（末尾と先頭も含む。空・1 点は許容）。

**計算量**

- $O(n)$

### signedArea

```cpp
double signedArea(const Polygon& P);
```

符号付き面積を返します。反時計回りなら正、時計回りなら負です。空・1 点・2 点なら 0 です。

$$
A=\frac12\sum_{i=0}^{n-1}p_i\times p_{(i+1)\bmod n}
$$

**制約**

- 3 点以上なら単純多角形。退化した空・1 点・2 点も許容。

**計算量**

- $O(n)$

<a id="api-polygon-area"></a>

### area

```cpp
double area(const Polygon& P);
```

`abs(signedArea(P))` を返します。

**制約**

- `signedArea` と同じ。

**計算量**

- $O(n)$

### perimeter

```cpp
double perimeter(const Polygon& P);
```

周長を返します。空・1 点なら 0、2 点なら両点の距離の 2 倍（退化多角形の周長の規約）を返します。

**制約**

- 3 点以上なら単純多角形。

**計算量**

- $O(n)$

### orientation

```cpp
int orientation(const Polygon& P);
```

符号付き面積の `sgn` を返します。反時計回りは 1、時計回りは -1、面積が 0 と判定される場合は 0。

**制約**

- `signedArea` と同じ。

**計算量**

- $O(n)$

### centroid

```cpp
Point centroid(const Polygon& P);
```

一様密度の多角形領域の重心を返します。頂点座標の単純平均ではありません。

$$
G=\frac{\sum_i (p_i+p_{i+1})(p_i\times p_{i+1})}{6A}
$$

ここで $A$ は符号付き面積、添字は循環します。

**制約**

- 単純多角形かつ `sgn(signedArea(P)) != 0`。

**計算量**

- $O(n)$

### isSimple

```cpp
bool isSimple(const Polygon& P);
```

3 点以上の相異なる頂点を持ち、辺の自己交差・非隣接辺の接触・隣接辺の重複がなく、面積が非零の場合に `true`。隣接辺の共通端点は許容します。閉じるために先頭頂点を末尾に重複させた入力は `false`。

**制約**

- 任意の有限な頂点列。

**計算量**

- $O(n^2)$

### isConvex

```cpp
bool isConvex(const Polygon& P, bool strict = false);
```

凸多角形なら `true`。`strict=false` では同一直線上に連続する頂点を許容し、`true` では全ての内角が 180 度未満であることも要求します。時計回りも許容します。

**制約**

- 単純多角形（この関数では自己交差の検証をしない）。

**計算量**

- $O(n)$

### convexHull

```cpp
Polygon convexHull(const std::vector<Point>& points, bool includeCollinear = false);
```

点集合の凸包を返します。単調鎖法を想定します。入力順序は任意で重複点を許容します。

- 3 頂点以上の非退化凸包は反時計回りで、厳密辞書順最小の点から始めます。
- `includeCollinear=false` では辺の途中の共線点を除き、`true` では凸包境界の入力点をすべて保持します。
- 空は空、異なる点が 1 個ならその点のみ。全点が共線なら `false` で両端のみ、`true` で異なる全点を厳密辞書順で返します（同じ点の繰り返しなし）。
- 重複除去は厳密座標一致、ソートは厳密辞書順。外積判定には `sgn` を使用します。

**制約**

- 共通制約を満たす。

**計算量**

- $O(n\log(n+1))$、補助領域 $O(n)$（ここで n は入力点数）。

<a id="api-polygon-contains"></a>

### contains

```cpp
int contains(const Polygon& P, const Point& p);
```

点の位置を `0`（外部）、`1`（辺・頂点上）、`2`（内部）で返します。境界を先に調べ、半直線と辺の交差回数の偶奇で内外を判定します。水平辺や頂点への交差は半開区間の規約で二重カウントしません。

**制約**

- 単純多角形。空なら外部、1 点・2 点ならその点・線分上のみ境界とする拡張も許容。

**計算量**

- $O(n+1)$

### containsConvex

```cpp
int containsConvex(const Polygon& P, const Point& p);
```

凸多角形での内外判定を `contains` と同じ値で返します。先頭頂点からの扇形分割を二分探索します。頂点・辺上は 1 です。

**制約**

- 反時計回りの狭義凸多角形。空・1 点・2 点も `contains` と同様に扱う。

**計算量**

- $O(1+\log(n+1))$

### convexCut

```cpp
Polygon convexCut(const Polygon& P, const line2d::Line& l);
```

有向直線の左側の閉半平面 $(l.end-l.begin)\times(p-l.begin)\geq0$ と凸集合 `P` の共通部分を返します。境界も残します。反時計回りで厳密辞書順最小の頂点から始め、重複点と辺途中の共線点を除きます。面積がない場合は空・点・線分で表します。右側を残したい場合は直線の両端を交換します。

**制約**

- 反時計回りの凸多角形（共線頂点可）または空・点・線分。直線の方向は非零。

**計算量**

- $O(n+1)$、出力領域を含め $O(n+1)$。

### convexIntersection

```cpp
Polygon convexIntersection(const Polygon& P, const Polygon& Q);
```

2 つの閉凸多角形の共通部分を返します。反時計回りで厳密辞書順最小の頂点から始め、重複点・辺途中の共線点を除きます。点または線分で接する場合も保持します。`Q` の各辺で `P` を順に切断する実装を想定します。

**制約**

- P, Q は反時計回りの凸多角形（共線頂点可）、いずれも面積が正。

**計算量**

- $O(m(n+m))$、補助領域 $O(n+m)$。

### convexIntersectionArea

```cpp
double convexIntersectionArea(const Polygon& P, const Polygon& Q);
```

`convexIntersection` の面積を返します。接触のみなら 0。

**制約**

- `convexIntersection` と同じ。

**計算量**

- $O(m(n+m))$

### convexUnionArea

```cpp
double convexUnionArea(const Polygon& P, const Polygon& Q);
```

2 凸多角形の和集合の面積を返します。和集合自体は凸とは限りません。

**制約**

- `convexIntersection` と同じ。

**計算量**

- $O(m(n+m))$

### convexDiameterPair

```cpp
std::pair<int, int> convexDiameterPair(const Polygon& P);
```

最遠の 2 頂点の添字を返します。複数の最適解がある場合はいずれか。2 頂点なら `{0,1}`、1 頂点なら `{0,0}`。回転キャリパー法を想定します。

**制約**

- 反時計回りの狭義凸多角形、または 1 点・2 点。空は不可。

**計算量**

- $O(n)$

### convexDiameter

```cpp
double convexDiameter(const Polygon& P);
```

凸集合の直径（任意の 2 点の最大距離）を返します。最遠頂点対を利用します。

**制約**

- `convexDiameterPair` と同じ。

**計算量**

- $O(n)$

### farthestPair

```cpp
std::pair<int, int> farthestPair(const std::vector<Point>& points);
```

入力点集合から最遠の 2 点の元の添字を返します。添字は相異なります。最適解が複数あるならいずれか。全点一致の場合も相異なる添字を返します。凸包と回転キャリパー法を用います。

**制約**

- `points.size() >= 2`。

**計算量**

- $O(n\log n)$（n は入力点数）。補助領域 $O(n)$。

### closestPair

```cpp
std::pair<int, int> closestPair(const std::vector<Point>& points);
```

入力点集合から最近の相異なる 2 点の添字を返します。複数の最適解があるならいずれか。重複座標も許容し、その場合は距離 0 の点対を返します。x 座標でソートした後、分割統治法を用います。

**制約**

- `points.size() >= 2`。

**計算量**

- $O(n\log n)$（n は入力点数）。補助領域 $O(n)$。

### convexTangentIndices

```cpp
std::pair<int, int> convexTangentIndices(const Polygon& P, const Point& p);
```

凸多角形の外部の点から引ける 2 本の支持接線の接点の添字を返します。第 1 要素は `p` から接点への有向直線の左側に多角形全体があるもの、第 2 要素は右側にあるもの。接線が辺全体に接する場合は、その辺の端点のいずれかを返します。凸性を利用する二分探索を想定します。

**制約**

- 反時計回りの狭義凸多角形、`containsConvex(P,p)==0`。

**計算量**

- $O(\log n)$（実装時に共線の分岐を検証すること）。

### intersectsPolygonSegment

```cpp
bool intersectsPolygonSegment(const Polygon& P, const line2d::Segment& s);
```

多角形の境界と線分が共通点を持つとき `true`。辺との重複や頂点での接触も含みます。線分全体が内部にあるだけなら `false`。

**制約**

- 単純多角形。長さ 0 の線分は点として扱う。

**計算量**

- $O(n)$

### overlapsPolygonSegment

```cpp
bool overlapsPolygonSegment(const Polygon& P, const line2d::Segment& s);
```

閉多角形領域と線分が共通点を持つとき `true`。境界での交差または端点の包含を調べます。

**制約**

- 単純多角形。長さ 0 の線分は点として扱う。

**計算量**

- $O(n)$

### intersectsPolygonPolygon

```cpp
bool intersectsPolygonPolygon(const Polygon& P, const Polygon& Q);
```

2 多角形の境界が共通点を持つとき `true`。辺同士の接触・重複を含みます。一方が他方の内部に完全に含まれるだけでは `false`。

**制約**

- P, Q は単純多角形。

**計算量**

- $O(nm)$

### overlapsPolygonPolygon

```cpp
bool overlapsPolygonPolygon(const Polygon& P, const Polygon& Q);
```

2 つの閉多角形領域が共通点を持つとき `true`。辺の交差・接触のほか、完全な包含も検出します。

**制約**

- P, Q は単純多角形。

**計算量**

- $O(nm)$

<a id="api-polygon-distancebetweenpointandpolygonboundary-distancebetweenpointandpolygon"></a>

### distanceBetweenPointAndPolygonBoundary / Polygon

```cpp
double distanceBetweenPointAndPolygonBoundary(const Point& p, const Polygon& P);
double distanceBetweenPointAndPolygon(const Point& p, const Polygon& P);
```

それぞれ点と多角形の境界、点と閉多角形領域の最小距離を返します。後者は点が内部または境界なら 0 です。

**制約**

- 単純多角形。

**計算量**

- $O(n)$

<a id="api-polygon-distancebetweenpolygonboundaries-distancebetweenpolygonandpolygon"></a>

### distanceBetweenPolygonBoundaries / PolygonAndPolygon

```cpp
double distanceBetweenPolygonBoundaries(const Polygon& P, const Polygon& Q);
double distanceBetweenPolygonAndPolygon(const Polygon& P, const Polygon& Q);
```

それぞれ境界同士、閉多角形領域同士の最小距離を返します。前者は一方が完全に他方の内部にあっても正の値となることがあります。後者は包含も含め共通点があれば 0。

**制約**

- P, Q は単純多角形。

**計算量**

- $O(nm)$

### polygonCircleIntersectionArea

```cpp
double polygonCircleIntersectionArea(const Polygon& P, const circle2d::Circle& c);
```

閉多角形領域と閉円板の共通部分の面積を返します。円の中心を原点に移して辺ごとに円周との交点で分割し、円内の部分は符号付き三角形面積、円外は符号付き扇形面積として積算し、最後に絶対値を取ります。半径 0 は 0。

**制約**

- 単純多角形。

**計算量**

- $O(n)$

### polygonCircleUnionArea

```cpp
double polygonCircleUnionArea(const Polygon& P, const circle2d::Circle& c);
```

閉多角形領域と閉円板の和集合の面積を返します。

**制約**

- 単純多角形。

**計算量**

- $O(n)$

### triangleArea

```cpp
double triangleArea(const Point& a, const Point& b, const Point& c);
```

三角形の面積 $|(b-a)\times(c-a)|/2$ を返します。退化三角形では 0。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

### triangleCentroid

```cpp
Point triangleCentroid(const Point& a, const Point& b, const Point& c);
```

3 頂点の平均を返します。退化三角形も許容します（頂点の平均として定義）。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

<a id="api-polygon-triangleincenter-trianglecircumcenter-triangleorthocenter"></a>

### triangleIncenter / Circumcenter / Orthocenter

```cpp
std::optional<Point> triangleIncenter(const Point& a, const Point& b, const Point& c);
std::optional<Point> triangleCircumcenter(const Point& a, const Point& b, const Point& c);
std::optional<Point> triangleOrthocenter(const Point& a, const Point& b, const Point& c);
```

それぞれ内心・外心・垂心を返します。退化した場合は `std::nullopt`。内心・外心は `circle2d::incircle` / `circumcircle` の中心を使えます。垂心は外心を O として `a+b+c-2*O` で求められます。

**制約**

- 共通制約を満たす。

**計算量**

- $O(1)$

## Appendix

### 原コードの互換性と既知の注意点

点・線の挙動は改変しない方針です。ただし、そのまま新規 API の内部に使うと問題が起きる箇所は、以下のように隔離します。

| 対象 | 原コードの注意点 | 円・多角形側の対応 |
| --- | --- | --- |
| `Point::operator==` / 非メンバ `operator==` | 厳密比較と近似比較が混在 | 明示的な座標比較または距離差の `sgn` を使う |
| `operator<` | EPS 付き比較は非推移的な同値関係を作る | 厳密辞書順の内部比較器 |
| `lineIntersection` | パラメータに絶対値を付けている | 符号付きパラメータを使う内部関数 |
| `segmentIntersection` | 共線の単一点接触でも座標が `error_val` | 判定のみを再利用可能。座標は独立に求める |
| `Line(a,b,c)` | `assert(-1)` は不正値を検出しない | 非零方向を事前条件にする |
| `distanceBetweenPointAndSegment` | 長さ 0 で除算が発生 | 点として別処理 |
| `error_val` | 有効な座標との衝突 | 新規 API は空・個数・optional を使う |

例：`l1 = Line(Point(0,0),Point(1,0))`、`l2 = Line(Point(-2,-1),Point(-2,1))` の真の交点は `(-2,0)` ですが、原 `lineIntersection(l1,l2)` は `(2,0)` を返します。新規内部の交点計算には次式を用いる設計とします。

$$
t=\frac{(l_2.begin-l_1.begin)\times v}{u\times v}
$$

$$
p=l_1.begin+tu
$$

外積が 0 と判定される場合は先に分岐します。これは新規 API 内部の設計であり、旧 API の変更ではありません。

EPS 比較器の反例：`(0,0)`, `(0.75*EPS,0)`, `(1.5*EPS,0)` では、前二者と後二者はそれぞれ同値扱いされますが、最初と最後は同値ではありません。よって任意の点集合のソートには適しません。

### 使用例

以下は実装後の使用イメージです。現時点ではビルド可能なライブラリを提供していません。

```cpp
#include "geometry2d.hpp"
using namespace geometry2d;

int main() {
    Point a(0, 0), b(4, 0), c(0, 3);
    line2d::Segment s(a, b);
    circle2d::Circle C(Point(2, 0), 1);
    auto xs = circle2d::circleSegmentIntersection(C, s);
    // xs = {(1,0), (3,0)}

    polygon2d::Polygon P = {a, b, c};
    double area = polygon2d::area(P);  // 6
    Point g = polygon2d::centroid(P);  // (4/3, 1)
    int location = polygon2d::contains(P, Point(1, 1)); // 2
}
```

### 実装時の検証項目

以下は実装後に行うべき受入試験です。今回実行したテスト結果ではありません。

| 対象 | 入力・条件 | 期待される結果 |
| --- | --- | --- |
| sgn | `-EPS`, `0`, `EPS` | すべて 0 |
| iSP | a=(0,0), b=(2,0), c=(1,1),(1,-1),(-1,0),(3,0),(1,0),(2,0) | 1,-1,-2,2,0,0 |
| 旧 lineIntersection | 上記の負のパラメータの例 | 原コードは (2,0)。数学的な正解とは区別 |
| 旧 segmentIntersection | (0,0)-(1,0) と (1,0)-(2,0) | `{true,error_val}` |
| 円と直線 | 単位円、y=0 / y=1 / y=2 | 2 / 1 / 0 点 |
| 円と半直線 | 単位円、(0,0) から (1,0) 方向 | (1,0) のみ |
| 円と線分 | 単位円、(-0.5,0)-(0.5,0) | 円周交差なし、円板とは重なる |
| 円と線分 | 単位円、(1,0)-(1,0) | 1 点 |
| 2 円 | 半径1、中心距離0 / 1 / 2 / 3 | 一致 / 2交点 / 外接 / 外部分離 |
| 2 円 | 半径3,1、中心距離1 / 2 | 内包 / 内接 |
| 点円 | 2 つの同じ半径 0 の円 | 交点 1、共通面積 0 |
| 接線 | 単位円、点 (0,0)/(1,0)/(2,0) | 0 / 1 / 2 本 |
| 凸包 | 空、1 点、重複点、全点共線 | 規定した退化凸集合 |
| 面積・重心 | (0,0),(4,0),(4,2),(0,2) | 面積8、重心(2,1)、順序反転で符号付き面積-8 |
| 内外判定 | 上の長方形、(2,1)/(0,1)/(0,0)/(5,1) | 2 / 1 / 1 / 0 |
| 凸切断 | 上の長方形、(2,0)→(2,1) | 左半分、面積4 |
| 凸共通部分 | 単位正方形と (1,0) だけ平行移動した正方形 | 共通部分は線分、面積0 |
| 最小包含円 | (0,0),(4,0),(2,0) | 中心(2,0)、半径2 |
| 最近点対 | 同じ座標の点を含む | 距離0、異なる添字 |
| 多角形と円板 | 円板が多角形の内部に完全にある | 円板の面積 |

追加の実装検証では、ランダムな小規模整数座標で凸包・点対・内外判定を愚直解と比較し、時計回り・反時計回り、平行、接触、共線、重複点、座標のスケールを変えたケースも確認します。最小包含円は小規模では 1～3 点を境界に持つ候補全列挙と比較します。AOJ CGL の対応問題を使って確認することも想定します。

### 設計範囲

平面走査による全交点列挙・円集合の和面積、任意の非凸多角形のブーリアン演算、穴付き多角形、厳密整数・有理数幾何、3 次元幾何は今回の範囲外です。基本型を変更せずに将来追加可能な機能とします。

## 参考資料

1. Sen_comp, [１．計算幾何の基本](https://sen-comp.hatenablog.com/entry/2020/03/10/015751) (2020-03-10) — EPS と基礎数学。
2. Sen_comp, [２．計算幾何のインフラ整備](https://sen-comp.hatenablog.com/entry/2020/03/12/145742) (2020-03-12) — Point、比較、iSP、角度判定。完成コードを優先。
3. Sen_comp, [３．直線、線分の計算幾何](https://sen-comp.hatenablog.com/entry/2020/03/14/183251) (2020-03-14) — Line、Ray、Segment、交点・距離・射影・鏡映。完成コードを優先。
4. 秀郁未, [プログラミングコンテストにおける計算幾何入門](https://www.ioi-jp.org/camp/2017/2017-sp_camp-hide.pdf) (2017、添付資料と同名、全79ページ) — p.9–17 点と誤差、p.21–25 線、p.26–29 円と三角形、p.30–46 面積・重心・凸包・内外判定、p.52–53 包含円・点対・凸切断・凸多角形の接線、p.73–78 誤差対策。円・多角形の関数名、戻り値、退化ケース、追加機能は本書独自の設計。
5. AtCoder, [AC Library: Segtree](https://atcoder.github.io/ac-library/production/document_ja/segtree.html) — 文書形式（宣言、機能説明、制約、計算量、使用例）の参考。
