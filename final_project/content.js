let wordIndex = {};
let model = null;

async function loadWordIndex() {
    const response = await fetch(chrome.runtime.getURL('word_index.json'));
    wordIndex = await response.json();
    console.log("Word index loaded");
}

async function loadModel() {
    model = await tf.loadGraphModel(chrome.runtime.getURL('model/model.json'));
    console.log("Model loaded");
}

// Preprocess function: ref ChatGPT
function preprocessText(text) {
    const vocabSize = 10000; 
    const maxLen = 100;      
    const oovTokenIndex = wordIndex["<OOV>"] || 1; 

    // Lowercase and split text
    const tokens = text.toLowerCase().split(/\s+/).map(word => {
        return wordIndex[word] || oovTokenIndex;
    });

    // Pad or truncate
    if (tokens.length > maxLen) {
        tokens.splice(maxLen);
    } else {
        while (tokens.length < maxLen) {
            tokens.push(0); // pad with zeros
        }
    }

    // Convert to tensor shape [1, maxLen]
    return tf.tensor([tokens]);
}

// Classify a video title
async function classifyTitle(title) {
    if (!model) {
        console.error("Model not loaded yet");
        return 0; // default to non-productive
    }

    const inputTensor = preprocessText(title);
    const prediction = model.execute(inputTensor);
    const result = (await prediction.data())[0];

    // Clean up tensors
    inputTensor.dispose();
    prediction.dispose();

    console.log(`Prediction for "${title}": ${result}`);
    return result > 0.35 ? 1 : 0; 
}

// Filter 
async function filterVideos() {
    const videos = document.querySelectorAll('ytd-rich-item-renderer');
    console.log(`Found ${videos.length} videos`);

    for (const video of videos) {
        const titleElement = video.querySelector('#video-title');
        if (titleElement) {
            const title = titleElement.textContent.trim();
            const isProductive = await classifyTitle(title);

            if (!isProductive) {
                console.log(`❌ Hiding: ${title}`);
                video.style.display = 'none';
            } else {
                console.log(`✅ Keeping: ${title}`);
            }
        }
    }
}

// for dynamically loaded videos
const observer = new MutationObserver(() => {
    filterVideos();
});

// Initialize
(async function init() {
    await loadWordIndex();
    await loadModel();
    observer.observe(document, { childList: true, subtree: true });
    filterVideos();
})();
    