import java.util.*;

public class Solution {

    static class Edge {
        int u, v, w;

        Edge(int u, int v, int w) {
            this.u = u;
            this.v = v;
            this.w = w;
        }
    }

    static int find(int x, int[] parent) {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x], parent);
    }

    static void unite(int a, int b, int[] parent, int[] rank) {
        a = find(a, parent);
        b = find(b, parent);

        if (a != b) {
            if (rank[a] < rank[b]) {
                parent[a] = b;
            } else if (rank[a] > rank[b]) {
                parent[b] = a;
            } else {
                parent[b] = a;
                rank[a]++;
            }
        }
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        int gNodes = sc.nextInt();
        int gEdges = sc.nextInt();

        List<Edge> edges = new ArrayList<>();

        for (int i = 0; i < gEdges; i++) {
            int u = sc.nextInt();
            int v = sc.nextInt();
            int w = sc.nextInt();
            edges.add(new Edge(u, v, w));
        }

        Collections.sort(edges, (a, b) -> {
            if (a.w != b.w)
                return a.w - b.w;
            return (a.u + a.v + a.w) - (b.u + b.v + b.w);
        });

        int[] parent = new int[gNodes + 1];
        int[] rank = new int[gNodes + 1];

        for (int i = 1; i <= gNodes; i++)
            parent[i] = i;

        int total = 0;

        for (Edge e : edges) {

            int pu = find(e.u, parent);
            int pv = find(e.v, parent);

            if (pu != pv) {
                total += e.w;
                unite(pu, pv, parent, rank);
            }
        }

        System.out.println(total);
    }
}
