/**
 * app.js
 * Main application entry point
 */

import { ELEMENT_IDS } from './constants.js';
import { toggleDisplay, clearStatus } from './utils.js';
import { initCreateGame } from './createGame.js';
import { initJoinGame } from './joinGame.js';
import { initMessaging } from './messaging.js';

/**
 * Application state
 */
const state = {
    ws: null,
    selectedGameFile: null,
    wsUrl: `ws://${window.location.host}`,
    isJoinConnection: false,
    isCreateConnection: false,
    expectedJoinResponse: ''
};

/**
 * DOM elements cache
 */
const elements = {
    // Message controls
    sendBtn: document.getElementById(ELEMENT_IDS.SEND_BTN),
    closeBtn: document.getElementById(ELEMENT_IDS.CLOSE_BTN),
    messageInput: document.getElementById(ELEMENT_IDS.MESSAGE_INPUT),
    sendStatus: document.getElementById(ELEMENT_IDS.SEND_STATUS),
    messagesContainer: document.getElementById(ELEMENT_IDS.MESSAGES_CONTAINER),
    connectionControls: document.getElementById(ELEMENT_IDS.CONNECTION_CONTROLS),

    // Create game elements
    gameFileInput: document.getElementById(ELEMENT_IDS.GAME_FILE_INPUT),
    createGameBtn: document.getElementById(ELEMENT_IDS.CREATE_GAME_BTN),
    createGameStatus: document.getElementById(ELEMENT_IDS.CREATE_GAME_STATUS),
    fileInfo: document.getElementById(ELEMENT_IDS.FILE_INFO),

    // Join game elements
    gameIdInput: document.getElementById(ELEMENT_IDS.GAME_ID_INPUT),
    joinGameBtn: document.getElementById(ELEMENT_IDS.JOIN_GAME_BTN),
    joinGameStatus: document.getElementById(ELEMENT_IDS.JOIN_GAME_STATUS),

    // Panel elements
    createGamePanel: document.getElementById(ELEMENT_IDS.CREATE_GAME_PANEL),
    joinGamePanel: document.getElementById(ELEMENT_IDS.JOIN_GAME_PANEL)
};

/**
 * Resets UI to initial state
 */
function resetToInitialState() {
    // Show panels
    toggleDisplay(elements.createGamePanel, true);
    toggleDisplay(elements.joinGamePanel, true);

    // Hide active connection UI
    toggleDisplay(elements.connectionControls, false);
    toggleDisplay(elements.messagesContainer, false);

    // Clear status messages
    clearStatus(elements.sendStatus);
    clearStatus(elements.joinGameStatus);
    clearStatus(elements.createGameStatus);

    // Clear inputs
    elements.messageInput.value = '';
    elements.gameIdInput.value = '';

    // Reset file input
    elements.gameFileInput.value = '';
    state.selectedGameFile = null;
    elements.createGameBtn.disabled = true;
    toggleDisplay(elements.fileInfo, false);
}

/**
 * Initialize the application
 */
function init() {
    // Initialize all modules
    initCreateGame(elements, state, resetToInitialState);
    initJoinGame(elements, state, resetToInitialState);
    initMessaging(elements, state);

    console.log('Social Gaming Client initialized');
}

// Start the application when DOM is ready
if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', init);
} else {
    init();
}
