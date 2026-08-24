namespace rushevich::gstd {
    class exception {
    public:
        exception() = default;
        [[nodiscard]] virtual const char* message() const noexcept {
	    return "???";
        }
        virtual ~exception() = default;
        exception(const exception&) = default;
        exception(exception&&) = default;
        exception& operator=(const exception&) = default;
	exception& operator=(exception&&) = default;
    };
} // namespace rushevich::gstd
