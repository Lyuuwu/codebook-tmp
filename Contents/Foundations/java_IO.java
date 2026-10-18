import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.util.StringTokenizer;

public class Main {
    public static void main(String[] args) {
        // 初始化快速輸入與輸出
        FastReader in = new FastReader();
        PrintWriter out = new PrintWriter(System.out);

        try {
            // --- 你的演算法寫在這裡 ---
            // 範例：讀取兩個整數並輸出和
            if (in.hasNext()) {
                int a = in.nextInt();
                int b = in.nextInt();
                out.println(a + b);
            }

        } catch (Exception e) {
            e.printStackTrace();
        } finally {
            // ⚠️ 關鍵：必須關閉或 flush，否則緩衝區的數據不會輸出
            out.flush();
        }
    }

    // 高效輸入類別
    static class FastReader {
        BufferedReader br;
        StringTokenizer st;

        public FastReader() {
            br = new BufferedReader(new InputStreamReader(System.in));
        }

        // 檢查是否還有下一個 Token（等同 hasNext）
        boolean hasNext() {
            while (st == null || !st.hasMoreElements()) {
                try {
                    String line = br.readLine();
                    if (line == null) return false;
                    st = new StringTokenizer(line);
                } catch (IOException e) {
                    return false;
                }
            }
            return true;
        }

        // 讀取字串 Token
        String next() {
            if (hasNext()) return st.nextToken();
            return null;
        }

        // 讀取整數
        int nextInt() {
            return Integer.parseInt(next());
        }

        // 讀取長整數
        long nextLong() {
            return Long.parseLong(next());
        }

        // 讀取浮點數
        double nextDouble() {
            return Double.parseDouble(next());
        }

        // 讀取一整行
        String nextLine() {
            String str = "";
            try {
                if (st != null && st.hasMoreTokens()) {
                    str = st.nextToken("\n");
                } else {
                    str = br.readLine();
                }
            } catch (IOException e) {
                e.printStackTrace();
            }
            return str;
        }
    }
}
