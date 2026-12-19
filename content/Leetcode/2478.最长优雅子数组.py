class Solution:
    def longestNiceSubarray(self, nums: list[int]) -> int:
        cnt = [0] * 32          # 统计每个 bit 位在当前窗口中被多少个元素占用
        pre = 0                 # 当前窗口所有元素的按位或
        l = 0
        ans = 0

        for r, x in enumerate(nums):
            # 如果 x 与窗口内已有位冲突，缩小窗口
            while pre & x:
                # 移除 nums[l] 的贡献
                for b in range(32):
                    if nums[l] >> b & 1:
                        cnt[b] -= 1
                        if cnt[b] == 0:
                            pre &= ~(1 << b)   # 该位没人用了，从 pre 中清掉
                l += 1

            # 把 x 加入窗口
            for b in range(32):
                if x >> b & 1:
                    cnt[b] += 1
            pre |= x
            ans = max(ans, r - l + 1)

        return ans
