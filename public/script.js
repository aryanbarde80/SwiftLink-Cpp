document.addEventListener('DOMContentLoaded', () => {
    const longUrlInput = document.getElementById('longUrl');
    const shortenBtn = document.getElementById('shortenBtn');
    const resultArea = document.getElementById('resultArea');
    const shortUrlInput = document.getElementById('shortUrl');
    const copyBtn = document.getElementById('copyBtn');
    const clickCountSpan = document.getElementById('clickCount');
    const refreshStatsBtn = document.getElementById('refreshStats');
    const errorArea = document.getElementById('errorArea');

    let currentShortCode = '';

    const showError = (message) => {
        errorArea.textContent = message;
        errorArea.classList.remove('hidden');
        resultArea.classList.add('hidden');
    };

    const hideError = () => {
        errorArea.classList.add('hidden');
    };

    const shortenUrl = async () => {
        const url = longUrlInput.value.trim();
        if (!url) {
            showError('Please enter a valid URL');
            return;
        }

        shortenBtn.disabled = true;
        shortenBtn.textContent = 'Processing...';
        hideError();

        try {
            const response = await fetch('/shorten', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ url })
            });

            const data = await response.json();

            if (response.ok) {
                currentShortCode = data.shortCode;
                const fullShortUrl = `${window.location.origin}/${currentShortCode}`;
                shortUrlInput.value = fullShortUrl;
                resultArea.classList.remove('hidden');
                updateStats();
                
                // Smooth scroll to result
                resultArea.scrollIntoView({ behavior: 'smooth', block: 'nearest' });
            } else {
                showError(data.error || 'Invalid URL. Please include http:// or https://');
            }
        } catch (err) {
            showError('Server connection failed. Please try again.');
        } finally {
            shortenBtn.disabled = false;
            shortenBtn.textContent = 'Shorten Now';
        }
    };

    const updateStats = async () => {
        if (!currentShortCode) return;

        try {
            const response = await fetch(`/stats/${currentShortCode}`);
            const data = await response.json();
            if (response.ok) {
                clickCountSpan.textContent = `${data.clicks} Clicks`;
            }
        } catch (err) {
            console.error('Failed to fetch stats');
        }
    };

    const copyToClipboard = () => {
        shortUrlInput.select();
        navigator.clipboard.writeText(shortUrlInput.value).then(() => {
            const originalText = copyBtn.textContent;
            copyBtn.textContent = 'Copied!';
            copyBtn.style.background = 'var(--success)';
            copyBtn.style.color = 'white';
            copyBtn.style.borderColor = 'var(--success)';
            
            setTimeout(() => {
                copyBtn.textContent = originalText;
                copyBtn.style.background = 'transparent';
                copyBtn.style.color = 'var(--primary)';
                copyBtn.style.borderColor = 'var(--primary)';
            }, 2000);
        });
    };

    shortenBtn.addEventListener('click', shortenUrl);
    copyBtn.addEventListener('click', copyToClipboard);
    refreshStatsBtn.addEventListener('click', updateStats);

    longUrlInput.addEventListener('keypress', (e) => {
        if (e.key === 'Enter') shortenUrl();
    });
});
