#ifndef IEFFECT_H
#define IEFFECT_H

/**
 * @class IEffect
 * @brief "Bản hợp đồng" (Interface) chung cho tất cả các hiệu ứng.
 *
 * Bất kỳ class hiệu ứng nào (SlideEffect, ScaleEffect, FadeEffect...)
 * cũng sẽ kế thừa (inherit) từ class này.
 *
 * Điều này cho phép chúng ta lưu tất cả các loại hiệu ứng
 * trong một danh sách duy nhất (ví dụ: std::vector<std::unique_ptr<IEffect>>),
 * giúp việc quản lý trở nên đơn giản.
 */
class IEffect
{
public:
    /**
     * @brief Hàm hủy ảo (Virtual Destructor).
     *
     * Đây là một dòng code BẮT BUỘC phải có cho bất kỳ class nào
     * được dùng làm lớp cơ sở (lớp cha) trong C++.
     *
     * Nó đảm bảo rằng khi bạn xóa một hiệu ứng (ví dụ: SlideEffect)
     * thông qua một con trỏ IEffect, hàm hủy của SlideEffect
     * sẽ được gọi, giúp giải phóng bộ nhớ đúng cách.
     */
    virtual ~IEffect() = default;

    /**
     * @brief Cập nhật logic hiệu ứng (Hàm ảo thuần túy).
     *
     * " = 0 " (pure virtual) biến đây thành một "hợp đồng" bắt buộc.
     * Nó nói rằng: "Bất kỳ class con nào kế thừa từ IEffect
     * (như SlideEffect) BẮT BUỘC phải tự viết hàm update()."
     *
     * Hàm này sẽ được gọi mỗi frame trong vòng lặp game.
     *
     * @param deltaTime Thời gian (giây) kể từ frame trước.
     */
    virtual void update(float deltaTime) = 0;

    /**
     * @brief Trả về true nếu nút bấm được click.
     * Hàm này sẽ được gọi mỗi frame trong vòng lặp game.
     */
    virtual void trigger() { };

    /**
     * @brief Kiểm tra xem hiệu ứng đã hoàn thành chưa (Hàm ảo thuần túy).
     *
     * " = 0 " (pure virtual) cũng là một "hợp đồng" bắt buộc.
     * Nó nói rằng: "Bất kỳ class con nào BẮT BUỘC phải
     * tự viết hàm isFinished()."
     *
     * Hàm này được dùng để biết khi nào nên xóa hiệu ứng khỏi danh sách.
     *
     * @return true nếu hiệu ứng đã kết thúc, ngược lại false.
     */
    virtual bool isFinished() const = 0;
};

#endif // IEFFECT_H
