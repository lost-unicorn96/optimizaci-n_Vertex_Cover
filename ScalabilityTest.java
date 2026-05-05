import java.util.*;

public class ScalabilityTest {
    static class Edge { int u, v; Edge(int u, int v) { this.u = u; this.v = v; } }

    public static int bruteForce(int n, List<Edge> edges) {
        int minSize = n;
        for (int i = 0; i < (1 << n); i++) {
            if (checkCover(i, edges)) {
                int size = Integer.bitCount(i);
                if (size < minSize) minSize = size;
            }
        }
        return minSize;
    }

    private static boolean checkCover(int mask, List<Edge> edges) {
        for (Edge e : edges) {
            if (((mask >> e.u) & 1) == 0 && ((mask >> e.v) & 1) == 0) return false;
        }
        return true;
    }

    public static int greedy(int n, List<Edge> edges) {
        List<Edge> temp = new ArrayList<>(edges);
        int count = 0;
        while (!temp.isEmpty()) {
            int[] deg = new int[n];
            for (Edge e : temp) { deg[e.u]++; deg[e.v]++; }
            int best = 0;
            for (int i = 1; i < n; i++) if (deg[i] > deg[best]) best = i;
            count++;
            int finalBest = best;
            temp.removeIf(e -> e.u == finalBest || e.v == finalBest);
        }
        return count;
    }

    public static void main(String[] args) {
        System.out.printf("%-10s %-20s %-20s\n", "Nodos", "T. Bruta (us)", "T. Greedy (us)");
        System.out.println("------------------------------------------------------------");

        for (int n = 5; n <= 25; n += 5) {
            List<Edge> edges = new ArrayList<>();
            for (int i = 0; i < n; i++) edges.add(new Edge(i, (i + 1) % n));

            long s1 = System.nanoTime();
            bruteForce(n, edges);
            long t1 = (System.nanoTime() - s1) / 1000;

            long s2 = System.nanoTime();
            greedy(n, edges);
            long t2 = (System.nanoTime() - s2) / 1000;

            System.out.printf("%-10d %-20d %-20d\n", n, t1, t2);
        }
    }
}